# FreeRTOS-RISCV-InterTaskComm

This project demonstrates **Inter-Task Communication** in **FreeRTOS** using **queues** on a **RISC-V QEMU** virtual machine.

---

## 🧠 Project Overview

Two tasks are created:
- **Producer Task:** Sends messages (integers or strings) to a queue.
- **Consumer Task (UART):** Receives data from the queue and prints via UART.

It shows how **task priorities** and **FreeRTOS queues** enable safe data exchange between concurrent tasks.

---

## ⚙️ Environment

- **Toolchain:** `riscv64-unknown-elf-gcc`
- **Emulator:** `QEMU-system-riscv32`
- **RTOS:** FreeRTOS Kernel
- **Platform:** RISC-V QEMU Virt machine

---

## 🏗️ Build Instructions

```bash
make -C build/gcc DEBUG=1
