#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <signal.h>
#include <dirent.h>
#include <limits>
#include <thread>
#include <chrono>
#include <sstream>
#include <iomanip>
#include <cerrno>
#include <cstring>
#include <ctime>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;
namespace fs = std::filesystem;

// All user-selected file operations stay inside the current project folder.
bool safePath(const string& name) {
    if (name.empty() || name == "." || name == "..") return false;
    fs::path p(name);
    if (p.is_absolute()) return false;
    for (const auto& part : p) if (part == "..") return false;
    return true;
}

string getInput(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

int getNumber(const string& prompt, int low, int high) {
    while (true) {
        cout << prompt;
        string s;
        getline(cin, s);
        try {
            size_t pos;
            int n = stoi(s, &pos);
            if (pos == s.size() && n >= low && n <= high) return n;
        } catch (...) {}
        cout << "Invalid input. Enter a number from " << low << " to " << high << ".\n";
    }
}

void runCommand(const string& command) {
    int result = system(command.c_str());
    if (result == -1) cerr << "Unable to run system command.\n";
}

string permissionString(mode_t m) {
    string s;
    const mode_t bits[] = {S_IRUSR,S_IWUSR,S_IXUSR,S_IRGRP,S_IWGRP,S_IXGRP,S_IROTH,S_IWOTH,S_IXOTH};
    const char chars[] = "rwxrwxrwx";
    for (int i=0;i<9;i++) s += (m & bits[i]) ? chars[i] : '-';
    return s;
}

void systemInformation() {
    cout << "\n-------- SYSTEM INFORMATION --------\n";
    cout << "Username: "; runCommand("whoami");
    cout << "Operating System: "; runCommand("uname -srm");
    cout << "Current Date and Time: "; runCommand("date");
    cout << "CPU Information:\n"; runCommand("lscpu | head -n 8");
    cout << "Memory Usage:\n"; runCommand("free -h");
    cout << "Disk Usage:\n"; runCommand("df -h .");
    cout << "System Uptime: "; runCommand("uptime -p");
}

void processMonitoring() {
    while (true) {
        cout << "\n-------- PROCESS MONITORING --------\n1. Display Running Processes\n2. Search for a Process\n3. Terminate a Process\n4. Back\n";
        int c = getNumber("Enter choice: ",1,4);
        if (c==1) runCommand("ps -eo pid,ppid,stat,comm --sort=pid | head -n 35");
        else if (c==2) {
            string name=getInput("Enter process name: ");
            if(name.empty() || !all_of(name.begin(), name.end(), [](unsigned char ch){ return isalnum(ch) || ch=='_' || ch=='-' || ch=='.'; })) { cout<<"Invalid process name.\n"; continue; }
            string cmd="pgrep -a -x -- '"+name+"'";
            int r=system(cmd.c_str());
            if(r!=0) cout<<"Process not found.\n";
        } else if(c==3) {
            int pid=getNumber("Enter PID to terminate: ",1,INT_MAX);
            if(pid==getpid() || pid==getppid()) { cout<<"Refusing to terminate this application or its parent.\n"; continue; }
            if(kill(pid,SIGTERM)==0) cout<<"Termination signal sent to PID "<<pid<<".\n";
            else cout<<"Could not terminate process: "<<strerror(errno)<<"\n";
        } else break;
    }
}

void fileManagement() {
    while(true) {
        cout<<"\n-------- FILE AND DIRECTORY MANAGEMENT --------\n1. Create File\n2. Create Directory\n3. Copy File\n4. Rename/Move File\n5. Delete File\n6. List Current Directory\n7. File Information\n8. Back\n";
        int c=getNumber("Enter choice: ",1,8);
        if(c==8) break;
        string a,b;
        try {
            if(c==1) {
                a=getInput("Enter file name: "); if(!safePath(a)) {cout<<"Invalid path.\n";continue;}
                if(fs::exists(a)){cout<<"A file with this name already exists.\n";continue;}
                ofstream f(a); if(f) cout<<"File created successfully.\n"; else cout<<"Could not create file.\n";
            } else if(c==2) {
                a=getInput("Enter directory name: "); if(!safePath(a)){cout<<"Invalid path.\n";continue;}
                cout<<(fs::create_directory(a)?"Directory created successfully.\n":"Directory already exists or could not be created.\n");
            } else if(c==3) {
                a=getInput("Source file: "); b=getInput("Destination file: ");
                if(!safePath(a)||!safePath(b)||!fs::is_regular_file(a)){cout<<"Invalid path or source file does not exist.\n";continue;}
                if(fs::exists(b)){cout<<"Destination already exists.\n";continue;}
                fs::copy_file(a,b); cout<<"File copied successfully.\n";
            } else if(c==4) {
                a=getInput("Current name: "); b=getInput("New name: ");
                if(!safePath(a)||!safePath(b)||!fs::exists(a)){cout<<"Invalid path or source does not exist.\n";continue;}
                if(fs::exists(b)){cout<<"Destination already exists.\n";continue;}
                fs::rename(a,b); cout<<"File/directory renamed or moved successfully.\n";
            } else if(c==5) {
                a=getInput("Name to delete: "); if(!safePath(a)||!fs::exists(a)){cout<<"Invalid path or item not found.\n";continue;}
                if(getInput("Type YES to confirm deletion: ")!="YES"){cout<<"Deletion cancelled.\n";continue;}
                cout<<(fs::remove(a)?"Deleted successfully.\n":"Could not delete item.\n");
            } else if(c==6) {
                for(const auto& e:fs::directory_iterator(".")) cout<<(e.is_directory()?"[DIR] ":"[FILE] ")<<e.path().filename().string()<<"\n";
            } else if(c==7) {
                a=getInput("Enter file name: "); if(!safePath(a)){cout<<"Invalid path.\n";continue;}
                struct stat st{}; if(stat(a.c_str(),&st)!=0){cout<<"File not found: "<<strerror(errno)<<"\n";continue;}
                cout<<"Size: "<<st.st_size<<" bytes\nPermissions: "<<permissionString(st.st_mode)<<"\nLast modified: "<<ctime(&st.st_mtime);
            }
        } catch(const fs::filesystem_error& e) { cout<<"File operation failed: "<<e.what()<<"\n"; }
    }
}

void forkCreation() {
    cout<<"\n-------- PROCESS CREATION USING fork() --------\nParent PID: "<<getpid()<<"\n";
    vector<pid_t> children;
    cout.flush();
    for(int i=1;i<=2;i++) {
        pid_t p=fork();
        if(p<0){perror("fork failed");continue;}
        if(p==0){cout<<"Child "<<i<<" PID: "<<getpid()<<" | Parent PID: "<<getppid()<<"\n"; sleep(i); cout<<"Child "<<i<<": Task completed.\n"; _exit(0);}
        children.push_back(p);
    }
    for(pid_t p:children){int status; if(waitpid(p,&status,0)>0) cout<<"Parent: Child "<<p<<" completed with status "<<(WIFEXITED(status)?WEXITSTATUS(status):-1)<<".\n";}
    cout<<"Parent: All created children have completed.\n";
}

void processExecution() {
    cout<<"\n-------- PROCESS EXECUTION USING exec() --------\n";
    cout<<"Before exec() call. The child will run the Linux echo program.\n"; cout.flush();
    pid_t p=fork();
    if(p<0){perror("fork");return;}
    if(p==0){execlp("echo","echo","Hello from the executed program!",(char*)nullptr); perror("execlp failed"); _exit(1);}
    int status; waitpid(p,&status,0);
    cout<<"Parent: Executed child finished. Exit status: "<<(WIFEXITED(status)?WEXITSTATUS(status):-1)<<"\n";
    cout<<"Note: successful exec() replaces the child program, so statements after exec() do not execute.\n";
}

void synchronization() {
    cout<<"\n-------- PROCESS TERMINATION AND SYNCHRONIZATION --------\n"; cout.flush();
    pid_t p=fork();
    if(p<0){perror("fork");return;}
    if(p==0){cout<<"Child: Performing task. PID="<<getpid()<<"\n"; sleep(1); cout<<"Child: Task completed; exiting with code 0.\n"; exit(0);}
    cout<<"Parent: Waiting for child...\n";
    int status=0; if(wait(&status)>0){cout<<"Parent: Child process finished.\n"; if(WIFEXITED(status)) cout<<"Child Exit Status: "<<WEXITSTATUS(status)<<"\n";}
    cout<<"A normal process ends and its status is collected by its parent.\n";
    cout<<"Demonstrating exit(1) with waitpid():\n"; cout.flush();
    pid_t q=fork(); if(q==0) _exit(1); if(q>0){int st=0;waitpid(q,&st,0);cout<<"Second child exit status: "<<(WIFEXITED(st)?WEXITSTATUS(st):-1)<<".\n";}

    cout<<"\nZombie demonstration: child exits; parent checks its state before collecting it.\n"; cout.flush();
    pid_t z=fork();
    if(z==0) _exit(0);
    if(z>0){
        sleep(1);
        string proc="/proc/"+to_string(z)+"/stat"; ifstream in(proc); string line; getline(in,line);
        size_t close=line.rfind(')');
        if(close!=string::npos && close+2<line.size() && line[close+2]=='Z') cout<<"Child "<<z<<" is temporarily a zombie (state Z).\n";
        else cout<<"Zombie state was too brief to observe on this system.\n";
        int st=0; waitpid(z,&st,0); cout<<"Parent collected the child's status with waitpid(); zombie removed.\n";
    }

    cout<<"\nOrphan demonstration: a child creates a grandchild and then exits.\n"; cout.flush();
    pid_t parentChild=fork();
    if(parentChild==0){
        pid_t grandchild=fork();
        if(grandchild==0){sleep(2); cout<<"Orphaned grandchild: my new parent PID is "<<getppid()<<".\n"; cout.flush(); _exit(0);}
        _exit(0);
    }
    if(parentChild>0){int st=0;waitpid(parentChild,&st,0);cout<<"Original parent: intermediate child ended; grandchild is now an orphan.\n";sleep(3);}
    cout<<"An orphan is a still-running child whose parent has ended and which is adopted by init/systemd.\n";
    cout<<"A zombie is a finished child whose parent has not yet collected its exit status.\n";
}

void permissionsManagement() {
    cout<<"\n-------- FILE PERMISSIONS MANAGEMENT --------\n";
    string name=getInput("Enter file name (inside project folder): ");
    if(!safePath(name)){cout<<"Invalid path.\n";return;}
    struct stat st{}; if(stat(name.c_str(),&st)!=0){cout<<"File not found: "<<strerror(errno)<<"\n";return;}
    cout<<"Current Permissions: "<<oct<<(st.st_mode&0777)<<dec<<" ("<<permissionString(st.st_mode)<<")\n";
    cout<<"1. 755\n2. 644\n3. 700\n";
    int c=getNumber("Choose permission: ",1,3); mode_t mode=(c==1?0755:(c==2?0644:0700));
    if(chmod(name.c_str(),mode)==0) cout<<"Permissions updated successfully. New Permissions: "<<oct<<mode<<dec<<"\n";
    else cout<<"Permission change failed: "<<strerror(errno)<<"\n";
    cout<<"r = read, w = write, x = execute. Owner, group and others each have these permission bits.\n";
}

void systemHealthReport() {
    cout<<"\n-------- SYSTEM HEALTH REPORT --------\nCPU:\n"; runCommand("lscpu | grep -E 'Model name|CPU\\(s\\)' | head -n 2");
    cout<<"Memory:\n"; runCommand("free -h"); cout<<"Disk:\n"; runCommand("df -h ."); cout<<"Uptime: "; runCommand("uptime -p");
    ofstream log("system_health_report.txt"); if(log){log<<"System Health Report generated at "<<time(nullptr)<<"\nSee terminal output for current CPU, memory, disk and uptime details.\n";cout<<"Report note saved to system_health_report.txt\n";}
}

bool backupFile(const string& source, const string& backupDir="Backup") {
    try {
        if(!safePath(source)||!fs::is_regular_file(source)) return false;
        fs::create_directories(backupDir);
        fs::path dest=fs::path(backupDir)/fs::path(source).filename();
        fs::copy_file(source,dest,fs::copy_options::overwrite_existing);
        return true;
    } catch(const fs::filesystem_error& e){cerr<<"Backup error: "<<e.what()<<"\n";return false;}
}

void automaticBackup() {
    string name=getInput("Enter file to back up: ");
    if(backupFile(name)) cout<<"Backup created in Backup/ successfully.\n";
    else cout<<"Backup failed. Check that the file exists and the path is valid.\n";
}

void integrationChallenge() {
    cout<<"\n-------- INTEGRATION CHALLENGE --------\n";
    try {
        fs::create_directories("StudentRecords");
        ofstream f("StudentRecords/student.txt");
        if(!f){cout<<"Could not create student file.\n";return;}
        f<<"Student File Processing System\nCreated by the Linux Toolkit.\n"; f.close();
        cout<<"1. StudentRecords/student.txt created.\n";
        if(chmod("StudentRecords/student.txt",0644)!=0){perror("chmod");return;}
        cout<<"2. Permission set to 644.\n3. Creating child and executing a separate program...\n";
        pid_t p=fork(); if(p<0){perror("fork");return;}
        if(p==0){execlp("echo","echo","Child process: Student file processing completed.",(char*)nullptr);perror("exec failed");_exit(1);}
        int status=0; waitpid(p,&status,0);
        cout<<"4. Parent waited. Final process status: "<<(WIFEXITED(status)?WEXITSTATUS(status):-1)<<"\n";
        if(backupFile("StudentRecords/student.txt","Backup")) cout<<"5. Backup created at Backup/student.txt.\n";
        else cout<<"Backup failed.\n";
        cout<<"Integration Challenge completed.\n";
    } catch(const fs::filesystem_error& e){cout<<"Integration failed: "<<e.what()<<"\n";}
}

void advancedFeatures() {
    while(true){
        cout<<"\n-------- ADVANCED FEATURES --------\n1. System Health Report\n2. Automatic Backup\n3. Integration Challenge\n4. Back\n";
        int c=getNumber("Enter choice: ",1,4);
        if(c==1) systemHealthReport(); else if(c==2) automaticBackup(); else if(c==3) integrationChallenge(); else break;
    }
}

int main() {
    cout<<"========================================\n LINUX SYSTEM ADMINISTRATION TOOLKIT\n========================================\n";
    while(true){
        cout<<"\n1. System Information\n2. Process Monitoring\n3. File and Directory Management\n4. Process Creation (fork)\n5. Process Execution (exec)\n6. Process Termination and Synchronization\n7. File Permissions Management\n8. Advanced Features\n9. Exit\n";
        int choice=getNumber("Enter your choice: ",1,9);
        switch(choice){
            case 1: systemInformation(); break;
            case 2: processMonitoring(); break;
            case 3: fileManagement(); break;
            case 4: forkCreation(); break;
            case 5: processExecution(); break;
            case 6: synchronization(); break;
            case 7: permissionsManagement(); break;
            case 8: advancedFeatures(); break;
            case 9: cout<<"Thank you for using the Linux Toolkit.\n"; return 0;
        }
    }
}
