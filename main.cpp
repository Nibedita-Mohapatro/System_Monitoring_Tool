#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <thread>
#include <chrono>
#include <csignal>
#include <cstring>
#include <dirent.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <sys/types.h>
#include <termios.h>
#include <fcntl.h>

using namespace std;

struct ProcessInfo {
    int pid;
    string name;
    double cpu_percent;
    double memory_percent;
    unsigned long memory_kb;
    string state;
};

class SystemMonitor {
private:
    vector<ProcessInfo> processes;
    bool running;
    bool paused;
    int sort_mode;
    unsigned long total_memory;
    double total_cpu_time;
    double prev_total_cpu_time;
    
    struct termios orig_termios;
    
    void disableRawMode() {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    }
    
    void enableRawMode() {
        tcgetattr(STDIN_FILENO, &orig_termios);
        struct termios raw = orig_termios;
        raw.c_lflag &= ~(ECHO | ICANON);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }
    
    void clearScreen() {
        cout << "\033[2J\033[1;1H";
    }
    
    void setColor(const string& color) {
        if (color == "red") cout << "\033[1;31m";
        else if (color == "green") cout << "\033[1;32m";
        else if (color == "yellow") cout << "\033[1;33m";
        else if (color == "blue") cout << "\033[1;34m";
        else if (color == "cyan") cout << "\033[1;36m";
        else if (color == "bold") cout << "\033[1m";
        else cout << "\033[0m";
    }
    
    void resetColor() {
        cout << "\033[0m";
    }
    
    unsigned long getTotalMemory() {
        struct sysinfo info;
        sysinfo(&info);
        return info.totalram / 1024;
    }
    
    double getCPUUsage() {
        ifstream stat_file("/proc/stat");
        string line;
        getline(stat_file, line);
        
        istringstream ss(line);
        string cpu;
        unsigned long user, nice, system, idle, iowait, irq, softirq, steal;
        
        ss >> cpu >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal;
        
        unsigned long total_time = user + nice + system + idle + iowait + irq + softirq + steal;
        unsigned long idle_time = idle + iowait;
        
        double total_diff = total_time - prev_total_cpu_time;
        double idle_diff = idle_time - total_cpu_time;
        
        prev_total_cpu_time = total_time;
        total_cpu_time = idle_time;
        
        if (total_diff == 0) return 0.0;
        
        return 100.0 * (total_diff - idle_diff) / total_diff;
    }
    
    void getMemoryInfo(unsigned long& used, unsigned long& available) {
        struct sysinfo info;
        sysinfo(&info);
        
        used = (info.totalram - info.freeram) / 1024;
        available = info.freeram / 1024;
    }
    
    string getProcessName(int pid) {
        string path = "/proc/" + to_string(pid) + "/comm";
        ifstream comm_file(path);
        string name;
        if (comm_file.is_open()) {
            getline(comm_file, name);
        }
        return name;
    }
    
    string getProcessState(int pid) {
        string path = "/proc/" + to_string(pid) + "/stat";
        ifstream stat_file(path);
        if (!stat_file.is_open()) return "?";
        
        string line;
        getline(stat_file, line);
        
        size_t pos1 = line.find('(');
        size_t pos2 = line.rfind(')');
        if (pos1 == string::npos || pos2 == string::npos) return "?";
        
        string after_name = line.substr(pos2 + 2);
        istringstream ss(after_name);
        char state;
        ss >> state;
        
        return string(1, state);
    }
    
    double getProcessCPU(int pid) {
        string path = "/proc/" + to_string(pid) + "/stat";
        ifstream stat_file(path);
        if (!stat_file.is_open()) return 0.0;
        
        string line;
        getline(stat_file, line);
        
        size_t pos1 = line.find('(');
        size_t pos2 = line.rfind(')');
        if (pos1 == string::npos || pos2 == string::npos) return 0.0;
        
        string after_name = line.substr(pos2 + 2);
        istringstream ss(after_name);
        
        char state;
        ss >> state;
        
        vector<unsigned long> values;
        unsigned long val;
        while (ss >> val) {
            values.push_back(val);
        }
        
        if (values.size() < 19) return 0.0;
        
        unsigned long utime = values[10];
        unsigned long stime = values[11];
        unsigned long starttime = values[18];
        unsigned long total_time = utime + stime;
        
        long uptime_ticks = sysconf(_SC_CLK_TCK);
        
        ifstream uptime_file("/proc/uptime");
        double uptime;
        uptime_file >> uptime;
        
        double seconds = uptime - (starttime / (double)uptime_ticks);
        if (seconds <= 0) return 0.0;
        
        double cpu_usage = 100.0 * ((total_time / (double)uptime_ticks) / seconds);
        return cpu_usage;
    }
    
    unsigned long getProcessMemory(int pid) {
        string path = "/proc/" + to_string(pid) + "/status";
        ifstream status_file(path);
        if (!status_file.is_open()) return 0;
        
        string line;
        while (getline(status_file, line)) {
            if (line.substr(0, 6) == "VmRSS:") {
                istringstream ss(line.substr(6));
                unsigned long mem_kb;
                ss >> mem_kb;
                return mem_kb;
            }
        }
        return 0;
    }
    
    void gatherProcesses() {
        processes.clear();
        DIR* dir = opendir("/proc");
        if (!dir) return;
        
        struct dirent* entry;
        while ((entry = readdir(dir)) != nullptr) {
            if (entry->d_type != DT_DIR) continue;
            
            string name = entry->d_name;
            if (!isdigit(name[0])) continue;
            
            int pid = stoi(name);
            
            ProcessInfo proc;
            proc.pid = pid;
            proc.name = getProcessName(pid);
            proc.state = getProcessState(pid);
            proc.cpu_percent = getProcessCPU(pid);
            proc.memory_kb = getProcessMemory(pid);
            proc.memory_percent = (proc.memory_kb * 100.0) / total_memory;
            
            processes.push_back(proc);
        }
        closedir(dir);
        
        sortProcesses();
    }
    
    void sortProcesses() {
        if (sort_mode == 1) {
            sort(processes.begin(), processes.end(), [](const ProcessInfo& a, const ProcessInfo& b) {
                return a.cpu_percent > b.cpu_percent;
            });
        } else if (sort_mode == 2) {
            sort(processes.begin(), processes.end(), [](const ProcessInfo& a, const ProcessInfo& b) {
                return a.memory_percent > b.memory_percent;
            });
        }
    }
    
    void displayHeader() {
        unsigned long used_mem, avail_mem;
        getMemoryInfo(used_mem, avail_mem);
        double cpu_usage = getCPUUsage();
        
        setColor("bold");
        cout << "==================================================================" << endl;
        cout << "               SYSTEM MONITOR - Real-Time Process Viewer          " << endl;
        cout << "==================================================================" << endl;
        resetColor();
        
        setColor("cyan");
        cout << "CPU Usage: ";
        if (cpu_usage > 80) setColor("red");
        else if (cpu_usage > 50) setColor("yellow");
        else setColor("green");
        cout << fixed << setprecision(2) << cpu_usage << "%";
        resetColor();
        
        setColor("cyan");
        cout << " | Memory: ";
        double mem_percent = (used_mem * 100.0) / total_memory;
        if (mem_percent > 80) setColor("red");
        else if (mem_percent > 50) setColor("yellow");
        else setColor("green");
        cout << used_mem / 1024 << " MB / " << total_memory / 1024 << " MB (" 
             << fixed << setprecision(1) << mem_percent << "%)";
        resetColor();
        cout << endl;
        
        cout << "Total Processes: " << processes.size();
        if (paused) {
            setColor("yellow");
            cout << " [PAUSED]";
            resetColor();
        }
        cout << endl;
        cout << "------------------------------------------------------------------" << endl;
    }
    
    void displayProcessList() {
        setColor("bold");
        cout << left << setw(8) << "PID" 
             << setw(25) << "NAME" 
             << setw(8) << "STATE"
             << setw(12) << "CPU%";
        if (sort_mode == 1) cout << " ▼";
        cout << setw(12) << "MEM%";
        if (sort_mode == 2) cout << " ▼";
        cout << setw(12) << "MEM (KB)" << endl;
        resetColor();
        
        cout << "------------------------------------------------------------------" << endl;
        
        int display_count = min(25, (int)processes.size());
        for (int i = 0; i < display_count; i++) {
            const auto& proc = processes[i];
            
            cout << left << setw(8) << proc.pid 
                 << setw(25) << proc.name.substr(0, 24)
                 << setw(8) << proc.state;
            
            if (proc.cpu_percent > 50) setColor("red");
            else if (proc.cpu_percent > 20) setColor("yellow");
            cout << setw(12) << fixed << setprecision(2) << proc.cpu_percent;
            resetColor();
            
            if (proc.memory_percent > 10) setColor("red");
            else if (proc.memory_percent > 5) setColor("yellow");
            cout << setw(12) << fixed << setprecision(2) << proc.memory_percent;
            resetColor();
            
            cout << setw(12) << proc.memory_kb << endl;
        }
    }
    
    void displayControls() {
        cout << "------------------------------------------------------------------" << endl;
        setColor("cyan");
        cout << "Controls: [c] Sort by CPU | [m] Sort by Memory | [k] Kill Process | [p] Pause/Resume | [q] Quit" << endl;
        resetColor();
    }
    
    char getKeyPress() {
        int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
        
        char c = 0;
        read(STDIN_FILENO, &c, 1);
        
        fcntl(STDIN_FILENO, F_SETFL, flags);
        return c;
    }
    
    void handleKillProcess() {
        paused = true;
        disableRawMode();
        
        cout << "\n";
        setColor("yellow");
        cout << "Enter PID to kill (0 to cancel): ";
        resetColor();
        
        int pid;
        cin >> pid;
        cin.ignore();
        
        if (pid == 0) {
            cout << "Operation cancelled." << endl;
        } else {
            setColor("red");
            cout << "Kill process " << pid << "? (y/n): ";
            resetColor();
            
            char confirm;
            cin >> confirm;
            cin.ignore();
            
            if (confirm == 'y' || confirm == 'Y') {
                if (kill(pid, SIGTERM) == 0) {
                    setColor("green");
                    cout << "Process " << pid << " terminated successfully." << endl;
                    resetColor();
                } else {
                    setColor("red");
                    cout << "Failed to kill process " << pid << ": " << strerror(errno) << endl;
                    resetColor();
                }
            } else {
                cout << "Operation cancelled." << endl;
            }
        }
        
        cout << "Press Enter to continue...";
        cin.get();
        
        enableRawMode();
        paused = false;
    }

public:
    SystemMonitor() : running(true), paused(false), sort_mode(1), total_cpu_time(0), prev_total_cpu_time(0) {
        total_memory = getTotalMemory();
        getCPUUsage();
    }
    
    void run() {
        enableRawMode();
        
        while (running) {
            if (!paused) {
                gatherProcesses();
            }
            
            clearScreen();
            displayHeader();
            displayProcessList();
            displayControls();
            
            auto start = chrono::steady_clock::now();
            
            while (chrono::steady_clock::now() - start < chrono::seconds(2)) {
                char key = getKeyPress();
                
                if (key == 'q' || key == 'Q') {
                    running = false;
                    break;
                } else if (key == 'c' || key == 'C') {
                    sort_mode = 1;
                    sortProcesses();
                } else if (key == 'm' || key == 'M') {
                    sort_mode = 2;
                    sortProcesses();
                } else if (key == 'p' || key == 'P') {
                    paused = !paused;
                } else if (key == 'k' || key == 'K') {
                    handleKillProcess();
                    break;
                }
                
                this_thread::sleep_for(chrono::milliseconds(100));
            }
        }
        
        disableRawMode();
        clearScreen();
        cout << "System Monitor terminated." << endl;
    }
};

int main() {
    cout << "Starting System Monitor..." << endl;
    cout << "Loading..." << endl;
    this_thread::sleep_for(chrono::seconds(1));
    
    SystemMonitor monitor;
    monitor.run();
    
    return 0;
}
