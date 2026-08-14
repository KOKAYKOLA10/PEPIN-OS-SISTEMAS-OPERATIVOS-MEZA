# PEPIN — Sistema Operativo Educativo

> **Desarrollo incremental de un sistema operativo educativo de 32 bits para la arquitectura x86**

![Estado](https://img.shields.io/badge/estado-en%20desarrollo-informational)
![Arquitectura](https://img.shields.io/badge/arquitectura-x86%2032--bit-blue)
![Lenguajes](https://img.shields.io/badge/lenguajes-C%20%7C%20NASM-orange)
![Emulador](https://img.shields.io/badge/emulador-QEMU-purple)

## 📌 Descripción

**PEPIN** es un sistema operativo educativo desarrollado de forma incremental para la arquitectura **x86 de 32 bits**, como proyecto de la asignatura de **Sistemas Operativos**.

El proyecto parte de un sector de arranque mínimo y evoluciona progresivamente hasta incorporar componentes fundamentales de un sistema operativo: interrupciones, modo usuario, llamadas al sistema, paginación, planificación de procesos, acceso a disco, sistema de archivos EXT2, carga de ejecutables ELF, GRUB2, biblioteca de usuario, minishell y señales entre procesos.

La implementación se documenta mediante código fuente, informes por capítulo y evidencias de ejecución en **QEMU**.

## 👤 Autor

- **Alumno:** Marcus Geuseppe Meza Zamalloa
- **Código:** 184206
- **Docente:** Edwin Carrasco Poblete
- **Curso:** Sistemas Operativos
- **Periodo:** 2026-I
- **Lugar:** Cusco, Perú

## 🎯 Objetivo

Diseñar, implementar y documentar de manera incremental un núcleo de sistema operativo de 32 bits para x86, integrando subsistemas fundamentales como:

- Arranque del sistema.
- Gestión de interrupciones.
- Cambio entre modo núcleo y modo usuario.
- Llamadas al sistema.
- Gestión de memoria mediante paginación.
- Planificación de procesos y multitarea.
- Acceso a disco.
- Sistema de archivos EXT2.
- Carga de ejecutables ELF.
- Arranque mediante GRUB2.
- Biblioteca mínima de usuario.
- Intérprete de comandos.
- Comunicación entre procesos mediante señales.

## 🧩 Evolución del proyecto

| Capítulo | Tema principal |
|---|---|
| II | Sector de arranque mínimo (Bootsector) |
| III | Separación entre sector de arranque y núcleo |
| IV | Automatización de compilación con Makefile |
| V | Modo protegido de 32 bits y primer código en C |
| VI | Modularización y compilación con GCC/LD |
| VIII | Gestión de interrupciones: IDT y PIC |
| IX | Controlador de teclado |
| X | Primer cambio de nivel de privilegio: modo usuario |
| XI | Llamadas al sistema (syscalls) |
| XII | Gestión de memoria mediante paginación |
| XIII | `printk` y biblioteca de memoria |
| XIV | Procesos y planificación cooperativa |
| XV | Refinamiento del planificador y cambio de contexto |
| XVI | Formato ELF y arranque mediante Multiboot |
| XVII | Consolidación del arranque directo por ELF |
| XVIII | Driver ATA y memoria dinámica del núcleo (`kmalloc`) |
| XIX | Lectura del sistema de archivos EXT2 |
| XX | Carga y ejecución de ejecutables ELF de usuario |
| XXI | Arranque mediante GRUB2 |
| XXII | Abstracción de archivos y biblioteca mínima de usuario |
| XXIII | Listas enlazadas para estructuras internas del núcleo |
| XXIV | Fallos de página, consola y minishell |
| XXV | Sistema de señales entre procesos |

> **Nota:** el material entregado/documentado actualmente enumera los capítulos II–VI y VIII–XXV; el capítulo VII no aparece en el informe ni en el paquete de informes disponible.

## 🛠️ Herramientas y tecnologías

- **NASM** — ensamblador para rutinas de bajo nivel.
- **GCC (`-m32`, freestanding)** — compilación del núcleo y programas de usuario.
- **GNU LD** — enlazado de objetos y generación de ejecutables.
- **GNU Make** — automatización de la compilación.
- **QEMU (`qemu-system-i386`)** — emulación del hardware x86.
- **GRUB2 / `grub-mkrescue`** — generación y arranque de imágenes ISO.
- **dd** — manipulación de imágenes de disco a nivel de bloques.

## 📁 Estructura del repositorio

```text
PEPIN-OS-SISTEMAS-OPERATIVOS-MEZA/
│
├── CAPITULO_2/
├── CAPITULO_3/
├── CAPITULO_4/
├── CAPITULO_5/
├── CAPITULO_6/
├── CAPITULO_8/
├── ...
├── CAPITULO_25/
│
├── DOCUMENTACION/
│   ├── SO.2026-I_MEZA_ZAMALLOA_PEPIN.pdf
│   ├── S0_2026-I_MEZA_ZAMALLOA_PEPIN_INFORMES.zip
│   └── SO_2026-I_MEZA_ZAMALLOA_SO-PEPIN.rar
│
└── README.md
```

### ¿Qué contiene cada capítulo?

En general, cada carpeta de capítulo contiene la implementación correspondiente a esa etapa del núcleo, incluyendo archivos como:

```text
Makefile
boot/
kern/
userland/
*.c
*.h
*.asm
*.diff
*.pdf
```

La composición exacta varía según la etapa de desarrollo.

## 📚 Documentación

La carpeta `DOCUMENTACION/` concentra los materiales complementarios del proyecto:

- **Informe general:** documento técnico completo del proyecto PEPIN.
- **Paquete ZIP:** informes individuales de los capítulos.
- **Archivo RAR:** paquete del proyecto entregado.

Los informes explican los objetivos, fundamentos, implementación, fragmentos de código y evidencias de ejecución de cada etapa.

## ▶️ Ejecución

El proyecto utiliza **Makefiles** para automatizar la compilación de las diferentes etapas.

Como cada capítulo representa una evolución del núcleo, se recomienda entrar primero en la carpeta del capítulo que se desea estudiar y revisar su `Makefile` y estructura interna antes de ejecutar la compilación.

Ejemplo:

```bash
cd CAPITULO_25
make
```

> Los comandos exactos pueden variar entre capítulos debido a la evolución de la arquitectura del proyecto.

## 🧠 Arquitectura conceptual

```text
                  PEPIN
                    │
        ┌───────────┴───────────┐
        │                       │
     Hardware                Usuario
        │                       │
        ▼                       ▼
   ┌─────────┐           ┌─────────────┐
   │   x86   │           │  userland   │
   └────┬────┘           └──────┬──────┘
        │                       │
        ▼                       │
   ┌─────────────┐              │
   │    Kernel   │◄─────────────┘
   ├─────────────┤
   │ GDT / IDT   │
   │ Syscalls    │
   │ Memoria     │
   │ Scheduling  │
   │ ATA / EXT2  │
   │ ELF / GRUB2 │
   │ Consola     │
   │ Señales     │
   └─────────────┘
        │
        ▼
      QEMU
```

## 📈 Progresión

El desarrollo sigue una estrategia incremental: cada capítulo agrega una capacidad al núcleo anterior. De esta manera, el proyecto permite observar cómo un programa de arranque mínimo evoluciona hacia un sistema operativo educativo con gestión de memoria, procesos, archivos, ejecutables, consola y comunicación entre procesos.

## 📄 Informe técnico

El informe general documenta el desarrollo completo del proyecto y presenta, para cada capítulo, el objetivo, la implementación, código representativo y evidencia de funcionamiento en QEMU.

## 🔗 Repositorio

**GitHub:**  
https://github.com/KOKAYKOLA10/PEPIN-OS-SISTEMAS-OPERATIVOS-MEZA

---

### Proyecto académico — Sistemas Operativos 2026-I

**PEPIN — Sistema Operativo Educativo**
