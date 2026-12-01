# Hoja de Ruta

## 1. Arranque y transición al kernel

Conseguir que el procesador llegue desde el encendido hasta nuestro código.
- Boot sector y BIOS
- Modo real y modo protegido
- GDT y selectores
- Loader y carga del ELF
- Linker script y entrada del kernel
- Primer código C freestanding
  
  *Resultado: la BIOS carga nuestro sistema y el loader transfiere el control al kernel.*
  

## 2. Interrupciones y excepciones

Permitir que la CPU y el hardware avisen al kernel de eventos.
- IDT y excepciones de CPU
- Manejo de errores como #UD, #GP y #PF
- PIC 8259 (Programmable Interrupt Controller) y remapeo de IRQ (Interrupt Request)
- Interrupciones hardware
- PIT: temporizador periódico
- EOI y control de interrupciones
  
  *Resultado: el kernel puede reaccionar a eventos hardware y medir el paso del tiempo.*
  

## 3. Gestión de memoria

Dejar de depender de direcciones físicas elegidas a mano.
- Mapa de memoria proporcionado por BIOS (E820)
- Distinguir memoria física disponible y reservada
- Gestión de frames físicos
- Activar paginación
- Espacio virtual del kernel
- Asignador dinámico (kmalloc o equivalente)
  
  *Resultado: el kernel puede reservar y proteger memoria de forma organizada.*
  

## 4. Drivers básicos y entrada/salida

Dar al kernel formas de interactuar con dispositivos reales.
- Mejorar consola VGA: cursor, líneas y scroll
- Teclado PS/2
- Controlador de interrupciones más organizado
- Lectura de sectores desde disco
- Abstracción inicial de dispositivos
  
  *Resultado: podremos interactuar con el sistema y leer datos desde dispositivos.*
  

## 5. Procesos y multitarea

Pasar de ejecutar un único kernel a gestionar varias tareas.
- Contexto de CPU: registros, pila y estado
- Estructura de proceso/tarea
- Scheduler
- Cambio de contexto
- Multitarea cooperativa y después preventiva
- Temporizador conectado al scheduler
  
  *Resultado: varias tareas pueden compartir la CPU.*
  

## 6. Modo usuario y llamadas al sistema

Separar los programas del kernel y definir cómo solicitan servicios.
- GDT con segmentos de usuario
- Niveles de privilegio (Ring 3 y Ring 0)
- TSS y cambio de pila al entrar al kernel
- Mecanismo de syscall
- Validación de parámetros y memoria de usuario
  
  *Resultado: los programas podrán ejecutarse sin tener acceso directo a todo el hardware.*
  

## 7. Sistema de archivos y programas

Convertir el kernel en un sistema capaz de cargar y ejecutar aplicaciones.
- Abstracción de archivos
- Sistema de archivos inicial (por ejemplo, FAT)
- Lectura de archivos desde disco
- Cargador de ejecutables ELF
- Primer programa en espacio de usuario
- Shell sencillo
  
  *Resultado: podremos arrancar el sistema y ejecutar programas propios.*


## 8. Refinamiento y servicios del sistema

Dar forma a un sistema operativo más completo y mantenible.
- Sincronización y primitivas de concurrencia
- Gestión de señales o mecanismos equivalentes
- Mejoras de drivers
- Red básica, si decidimos abordarla
- Herramientas de depuración y diagnóstico
- Organización y limpieza de interfaces del kernel
  
  *Resultado: un sistema pequeño, pero con una arquitectura reconocible y extensible.*