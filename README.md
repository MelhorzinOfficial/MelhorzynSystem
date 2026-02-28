# MelhorzynSystem

```
 ███╗   ███╗███████╗██╗     ██╗  ██╗ ██████╗ ██████╗ ███████╗██╗   ██╗███████╗
 ████╗ ████║██╔════╝██║     ██║  ██║██╔═══██╗██╔══██╗╚══███╔╝╚██╗ ██╔╝██╔════╝
 ██╔████╔██║█████╗  ██║     ███████║██║   ██║██████╔╝  ███╔╝  ╚████╔╝ ███████╗
 ██║╚██╔╝██║██╔══╝  ██║     ██╔══██║██║   ██║██╔══██╗ ███╔╝    ╚██╔╝  ╚════██║
 ██║ ╚═╝ ██║███████╗███████╗██║  ██║╚██████╔╝██║  ██║███████╗   ██║   ███████║
 ╚═╝     ╚═╝╚══════╝╚══════╝╚═╝  ╚═╝ ╚═════╝ ╚═╝  ╚═╝╚══════╝   ╚═╝   ╚══════╝
                          S Y S T E M   v0.1.0
```

> **Um sistema operacional bare-metal x86 com tema futurista.**  
> Codename: **Genesis**

---

## Sobre

MelhorzynSystem é um sistema operacional hobby para arquitetura x86 (i386), escrito do zero. O sistema inclui:

- **Bootloader Multiboot2** compatível com GRUB
- **Kernel monolítico** com drivers de hardware
- **VGA Text Mode** com tema futurista em ciano/escuro
- **Driver de teclado PS/2** com layout US
- **Gerenciamento de memória** (heap allocator com first-fit)
- **Sistema de arquivos virtual** (RAM-based)
- **Shell interativo** com histórico e tab-completion
- **23+ comandos** built-in
- **Build system** com Makefile e TypeScript tooling

---

## Arquitetura

```
┌─────────────────────────────────────────────┐
│                  Shell Layer                 │
│        (commands, apps, user interface)      │
├─────────────────────────────────────────────┤
│               File System (VFS)              │
│           (RAM-based, tree structure)        │
├─────────────────────────────────────────────┤
│                 Kernel Core                  │
│    (memory, interrupts, timer, keyboard)     │
├─────────────────────────────────────────────┤
│              Hardware Abstraction            │
│        (VGA, PIC, PIT, PS/2, I/O ports)     │
├─────────────────────────────────────────────┤
│              Boot Layer (ASM)                │
│       (Multiboot2, GDT, IDT stubs)          │
└─────────────────────────────────────────────┘
```

---

## Estrutura do Projeto

```
MelhorzynSystem/
├── Makefile                    # Build system principal
├── linker.ld                   # Script do linker
├── grub.cfg                    # Configuração do GRUB
├── package.json                # Dependências TypeScript
├── tsconfig.json               # Config TypeScript
│
├── include/
│   └── melhorzynsystem.h       # Header global do sistema
│
├── src/
│   ├── boot/
│   │   ├── boot.asm            # Entry point (Multiboot2)
│   │   ├── gdt.asm             # Global Descriptor Table
│   │   └── idt_asm.asm         # ISR/IRQ stubs em Assembly
│   │
│   ├── kernel/
│   │   ├── kernel.c            # Kernel main + boot splash
│   │   ├── vga.c/h             # VGA text mode driver
│   │   ├── idt.c/h             # Interrupt Descriptor Table
│   │   ├── keyboard.c/h        # Driver de teclado PS/2
│   │   ├── timer.c/h           # Timer (PIT)
│   │   ├── memory.c/h          # Heap allocator
│   │   ├── string.c/h          # Funções de string
│   │   └── io.h                # Operações de I/O (inline asm)
│   │
│   ├── fs/
│   │   └── vfs.c/h             # Sistema de arquivos virtual
│   │
│   └── shell/
│       ├── shell.c/h           # Shell interativo
│       └── commands.c/h        # Comandos built-in
│
└── tools/
    ├── build.ts                # Script de build (TypeScript)
    ├── run.ts                  # Launcher QEMU
    ├── debug.ts                # Debug com GDB
    ├── clean.ts                # Limpeza
    └── create-iso.ts           # Criação de ISO
```

---

## Pré-requisitos

### Toolchain (cross-compiler)

```bash
# Ubuntu/Debian
sudo apt install build-essential nasm qemu-system-x86 grub-pc-bin xorriso

# Cross-compiler (recomendado)
# Baixe i686-elf-gcc de: https://wiki.osdev.org/GCC_Cross-Compiler
# Ou compile você mesmo:
sudo apt install libgmp-dev libmpfr-dev libmpc-dev
# Siga: https://wiki.osdev.org/GCC_Cross-Compiler

# Se não tiver cross-compiler, o Makefile usa gcc com -m32:
sudo apt install gcc-multilib
```

### Windows (WSL recomendado)

```powershell
# Instale WSL2 e use Ubuntu dentro dele
wsl --install

# Dentro do WSL:
sudo apt install build-essential nasm qemu-system-x86
```

### TypeScript Tools (opcional)

```bash
npm install
```

---

## Compilação e Execução

### Com Make (recomendado)

```bash
# Compilar o kernel
make

# Compilar e rodar no QEMU
make run

# Criar ISO bootável
make iso

# Rodar ISO no QEMU
make run-iso

# Debug com GDB
make debug

# Limpar artefatos
make clean
```

### Com TypeScript

```bash
# Instalar dependências
npm install

# Compilar
npm run build

# Rodar no QEMU
npm run run

# Debug
npm run debug

# Limpar
npm run clean
```

---

## Comandos do Shell

### Navegação
| Comando | Descrição |
|---------|-----------|
| `ls [path]` | Listar conteúdo do diretório |
| `cd <path>` | Mudar diretório |
| `pwd` | Mostrar diretório atual |

### Operações de Arquivo
| Comando | Descrição |
|---------|-----------|
| `touch <name>` | Criar arquivo vazio |
| `mkdir <name>` | Criar diretório |
| `cat <file>` | Mostrar conteúdo do arquivo |
| `write <file> <text>` | Escrever texto no arquivo |
| `rm <file>` | Remover arquivo |
| `mv <old> <new>` | Renomear arquivo |

### Sistema
| Comando | Descrição |
|---------|-----------|
| `sysinfo` | Informações do sistema |
| `meminfo` | Informações de memória |
| `neofetch` | Info fancy do sistema |
| `uptime` | Tempo de execução |
| `whoami` | Usuário atual |
| `hostname` | Nome do host |
| `version` | Versão do OS |

### Utilitários
| Comando | Descrição |
|---------|-----------|
| `echo <text>` | Imprimir texto |
| `calc <n1> <op> <n2>` | Calculadora (`+ - * / %`) |
| `color <0-15>` | Mudar cor do terminal |
| `clear` | Limpar tela |
| `help` | Lista de comandos |
| `reboot` | Reiniciar |
| `shutdown` | Desligar |

---

## Funcionalidades

### Tema Futurista
- Esquema de cores ciano/escuro
- ASCII art no boot splash
- Prompt estilizado com cores
- Neofetch com paleta de cores

### Shell Avançado
- Histórico de comandos (setas ↑↓)
- Tab-completion para comandos
- Prompt com usuário, hostname e diretório
- Mensagens de erro coloridas

### Gerenciamento de Memória
- Heap allocator com first-fit
- Coalescing de blocos livres
- Detecção de corrupção de heap
- `kmalloc`, `kfree`, `kcalloc`, `krealloc`

### Sistema de Arquivos
- Baseado em RAM (volátil)
- Estrutura de árvore
- Diretórios aninhados
- Leitura/escrita de arquivos
- Diretórios padrão: `/home`, `/bin`, `/etc`, `/tmp`, `/dev`

---

## Roadmap

- [x] Bootloader Multiboot2
- [x] VGA Text Mode Driver
- [x] IDT + PIC (Interrupts)
- [x] Keyboard Driver (PS/2)
- [x] Timer (PIT)
- [x] Memory Manager
- [x] Virtual File System
- [x] Interactive Shell
- [x] Built-in Commands
- [ ] Framebuffer Graphics (GUI)
- [ ] Window Manager
- [ ] Mouse Driver (PS/2)
- [ ] Desktop Environment
- [ ] Paging / Virtual Memory
- [ ] Process Scheduler
- [ ] ELF Binary Loading
- [ ] Network Stack (NE2000/RTL8139)
- [ ] Sound Driver (PC Speaker/AC97)
- [ ] ACPI Power Management
- [ ] FAT32 File System
- [ ] Text Editor (Notepad app)
- [ ] File Manager (GUI)
- [ ] Calculator (GUI)
- [ ] Settings App (GUI)
- [ ] Simple Browser (text-based)

---

## Referências

- [OSDev Wiki](https://wiki.osdev.org/)
- [Intel x86 Manuals](https://www.intel.com/sdm)
- [Multiboot2 Specification](https://www.gnu.org/software/grub/manual/multiboot2/)
- [James Molloy's Kernel Tutorials](http://www.jamesmolloy.co.uk/tutorial_html/)

---

## Licença

MIT License - Veja [LICENSE](LICENSE) para mais detalhes.

---

*MelhorzynSystem v0.1.0 "Genesis" - Um sistema operacional criado com paixão.*
