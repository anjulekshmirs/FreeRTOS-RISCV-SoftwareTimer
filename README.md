# FreeRTOS-RISCV-EventDriven

This project demonstrates **event-driven task synchronization** using **FreeRTOS Event Groups** on a **RISC-V QEMU** virtual platform.

---

## 🧩 Overview
In this project, three simulated **sensor tasks** set event flags when new data is ready.  
A **controller task** waits for all sensors to signal readiness using `xEventGroupWaitBits()` before processing the data.

This illustrates **real-time synchronization**, **multi-task coordination**, and **bitwise event signaling** — key concepts in embedded systems design.

---

## ⚙️ Features
- Implemented using **FreeRTOS Event Groups**
- Demonstrates inter-task communication and synchronization
- Runs on **RISC-V QEMU** virtual machine
- Clean modular design following FreeRTOS task conventions

---

## 🛠️ Build Instructions

1. Navigate to project directory:
   ```bash
   cd ~/project_rtos/FreeRTOS/FreeRTOS/Demo/FreeRTOS_EventDriven
   ```
2.Clean previous builds:
   ```bash
   make -C build/gcc clean
   ```
3.Build the project in debug mode:
   ```bash
   make -C build/gcc DEBUG=1
   ```
4.Run the project using QEMU:
  ```bash
  qemu-system-riscv32 -nographic -machine virt -net none \
  -chardev stdio,id=con,mux=on -serial chardev:con \
  -mon chardev=con,mode=readline -bios none \
  -smp 4 -kernel ./build/gcc/output/RTOSDemo.elf
  ```
