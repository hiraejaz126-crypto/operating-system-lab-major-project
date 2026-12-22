# Linux System Administration Toolkit

A C++ console-based **Linux System Administration Toolkit** developed for Ubuntu Linux. This project demonstrates core Operating System concepts—including process control, synchronization, file management, and permission handling—through an interactive menu-driven interface.

## 📋 Features

* **System Information:** Displays current user, kernel/OS details, date/time, CPU specs (`lscpu`), memory (`free`), disk usage (`df`), and system uptime.
* **Process Monitoring:** Lists active processes (`ps`), searches running processes by name (`pgrep`), and terminates processes safely via `SIGTERM` (`kill`).
* **File & Directory Management:** Creates, copies, renames/moves, deletes, lists, and inspects files/directories safely restricted within the project directory (`std::filesystem` & `stat`).
* **Process Creation (`fork()`):** Spawns multiple child processes and tracks their PIDs and completion statuses.
* **Process Execution (`exec()`):** Replaces a child process image using `execlp()` to run external Linux commands.
* **Termination & Synchronization:** Demonstrates `wait()`, `waitpid()`, exit status collection, **zombie** process states (`/proc`), and **orphan** process adoption.
* **File Permissions Management:** Views octal/symbolic file permissions and updates access modes (`755`, `644`, `700`) using `chmod()`.
* **Advanced Features:**
  * *System Health Report:* Logs system metrics to `system_health_report.txt`.
  * *Automatic Backup:* Copies specified files into a `Backup/` directory.
  * *Integration Challenge:* Combines directory creation, file writing, `chmod`, `fork`/`exec`, `waitpid`, and automated backup in one workflow.

## 🛠️ Prerequisites
* **Operating System:** Ubuntu Linux (or any POSIX-compliant Linux distribution)
* **Compiler:** `g++` with **C++17** support (required for `<filesystem>`)

Install `g++` if not already available:
```bash
sudo apt update
sudo apt install g++ -y
```

## 🚀 How to Compile and Run

1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd operating-system-lab-major-project
   ```

2. **Compile with C++17 enabled:**
   ```bash
   g++ -std=c++17 main.cpp -o linux_toolkit
   ```

3. **Run the program:**
   ```bash
   ./linux_toolkit
   ```

## 📂 Repository Structure
* `main.cpp` – Complete C++ source code for the Linux System Administration Toolkit.
* `README.md` – Project overview, features, and build instructions.
