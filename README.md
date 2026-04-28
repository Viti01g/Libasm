# libasm - Assembly Library

![42 Proyect](https://cdn.tokyotechlab.com/Blog/Blog%202024/Blog%20T7/ngon_ngu_lap_trinh_assembly_964e6a3fe1.webp)

Proyecto de 42 que implementa funciones de la biblioteca estándar de C en lenguaje ensamblador ARM64 para macOS (Apple Silicon).

## 📋 Descripción

Este proyecto recrea funciones esenciales de C en ensamblador, proporcionando una comprensión profunda de:
- Lenguaje ensamblador ARM64
- Convención de llamadas de funciones
- Syscalls de macOS
- Gestión de estructuras de datos
- Manipulación de memoria a bajo nivel

## 🛠️ Compilación

### Requisitos
- macOS con Apple Silicon (ARM64)
- `as` (ensamblador de LLVM)
- `gcc` o `clang`
- `make`

### Comandos

```bash
# Compilar solo funciones obligatorias
make

# Compilar con funciones bonus
make bonus

# Limpiar archivos objeto
make clean

# Limpiar todo (incluyendo libasm.a)
make fclean

# Recompilar desde cero
make re
```

### Comportamiento del Makefile

El Makefile está optimizado para evitar recompilaciones innecesarias:

- ✅ `make bonus` ejecutado dos veces seguidas → **"Nothing to be done for 'bonus'"**
- ✅ Solo recompila archivos modificados
- ✅ Usa archivo centinela `.bonus` para rastrear el estado
- ✅ `make` después de `make bonus` → Solo recompila las obligatorias y elimina `.bonus`
- ✅ Sin relinking innecesario

**Ejemplo de flujo:**
```bash
make          # Compila funciones obligatorias
make bonus    # Añade funciones bonus
make bonus    # ✅ "Nothing to be done for 'bonus'" (no recompila)
```

## 📚 Funciones Implementadas

### Funciones Obligatorias

| Función | Descripción | Prototipo |
|---------|-------------|-----------|
| `ft_strlen` | Calcula la longitud de una cadena | `size_t ft_strlen(const char *s)` |
| `ft_strcpy` | Copia una cadena | `char *ft_strcpy(char *dst, const char *src)` |
| `ft_strcmp` | Compara dos cadenas | `int ft_strcmp(const char *s1, const char *s2)` |
| `ft_write` | Syscall de escritura | `ssize_t ft_write(int fd, const void *buf, size_t count)` |
| `ft_read` | Syscall de lectura | `ssize_t ft_read(int fd, void *buf, size_t count)` |
| `ft_strdup` | Duplica una cadena | `char *ft_strdup(const char *s)` |

### Funciones Bonus ⭐

| Función | Descripción | Prototipo |
|---------|-------------|-----------|
| `ft_atoi_base` | Convierte string a int en base específica | `int ft_atoi_base(char *str, char *base)` |
| `ft_list_push_front` | Añade elemento al inicio de lista | `void ft_list_push_front(t_list **begin_list, void *data)` |
| `ft_list_size` | Retorna tamaño de lista | `int ft_list_size(t_list *begin_list)` |
| `ft_list_sort` | Ordena lista | `void ft_list_sort(t_list **begin_list, int (*cmp)())` |
| `ft_list_remove_if` | Elimina elementos que coincidan | `void ft_list_remove_if(t_list **begin_list, void *data_ref, int (*cmp)(), void (*free_fct)(void *))` |

## 🧪 Pruebas

### Tests Automáticos (Funciones Obligatorias)
```bash
gcc -Wall -Wextra -Werror test_auto.c -L. -lasm -o test_auto
./test_auto
```

### Tests Bonus
```bash
gcc -Wall -Wextra -Werror test_bonus.c -L. -lasm -o test_bonus
./test_bonus
```

### Tests Interactivos
```bash
# Test funciones obligatorias
gcc -Wall -Wextra -Werror main.c -L. -lasm -o test
./test

# Test funciones bonus (interactivo con menú)
gcc -Wall -Wextra -Werror main_bonus.c -L. -lasm -o bonus_interactive
./bonus_interactive
```

## 📐 Estructura de Lista (Bonus)

```c
typedef struct s_list
{
    void            *data;
    struct s_list   *next;
}   t_list;
```

## 🎯 Ejemplos de Uso

### Ejemplo básico
```c
#include "libasm.h"
#include <stdio.h>

int main(void)
{
    char *str = "Hello, Assembly!";
    printf("Longitud: %zu\n", ft_strlen(str));
    
    char *dup = ft_strdup(str);
    printf("Duplicado: %s\n", dup);
    free(dup);
    
    return (0);
}
```

### Ejemplo con listas
```c
#include "libasm.h"

int main(void)
{
    t_list *list = NULL;
    
    ft_list_push_front(&list, "tres");
    ft_list_push_front(&list, "dos");
    ft_list_push_front(&list, "uno");
    
    printf("Tamaño: %d\n", ft_list_size(list));  // Output: 3
    
    return (0);
}
```

## 🔧 Detalles Técnicos

### Sintaxis
- **Sintaxis ARM64** (no Intel x86-64)
- Usa ensamblador **`as`** de LLVM, no NASM
- Convención de llamadas de macOS/ARM64

### Registros ARM64
- **x0-x7**: Argumentos de función y retorno
- **x8-x15**: Registros temporales  
- **x16-x18**: Registros especiales (syscalls)
- **x19-x28**: Registros preservados
- **x29**: Frame pointer
- **x30**: Link register (dirección de retorno)
- **sp**: Stack pointer

### Syscalls en macOS
- **write**: `mov x16, #4; svc #0x80`
- **read**: `mov x16, #3; svc #0x80`

## ✅ Resultados de Tests

### Funciones Obligatorias
- ✅ ft_strlen: 5/5 tests pasados
- ✅ ft_strcpy: 4/4 tests pasados
- ✅ ft_strcmp: 7/7 tests pasados
- ✅ ft_write: Funcional
- ✅ ft_strdup: 4/4 tests pasados

### Funciones Bonus
- ✅ ft_atoi_base: 8/8 tests pasados
- ✅ ft_list_push_front: Funcional
- ✅ ft_list_size: 4/4 tests pasados
- ✅ ft_list_sort: Funcional (Bubble Sort)
- ✅ ft_list_remove_if: Funcional

## 📝 Notas

- Este proyecto está optimizado para **macOS con Apple Silicon (ARM64)**
- Para arquitecturas x86-64, se necesitaría reescribir en sintaxis Intel con NASM
- Las funciones manejan errores básicos pero no implementan `errno` completamente
- `ft_list_sort` usa algoritmo Bubble Sort (O(n²))

## 👤 Autor

Proyecto realizado como parte del currículum de 42

## 📜 Licencia

Este proyecto es de código abierto y está disponible para fines educativos.
