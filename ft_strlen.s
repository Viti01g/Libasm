// ft_strlen.s - Calcula la longitud de una cadena (strlen en ensamblador ARM64)
// Prototipo: size_t ft_strlen(const char *s);
// Parámetros:
//   x0 = puntero a la cadena (const char *s)
// Retorno:
//   x0 = longitud de la cadena (número de caracteres antes del '\0')

.global _ft_strlen      // Declara la función como global (exportada)
.align 2                // Alinea el código a 4 bytes (2^2 = 4)

_ft_strlen:
	mov x1, #0          // x1 = 0 (contador/índice, inicializado a 0)

.loop:                  // Bucle principal
	ldrb w2, [x0, x1]   // w2 = byte en [x0 + x1] (lee el carácter en la posición actual)
	                    // ldrb = load byte (carga 1 byte, 8 bits)
	                    // w2 es la versión de 32 bits de x2
	cbz w2, .end        // if (w2 == 0) goto .end (si encontramos '\0', terminamos)
	                    // cbz = compare and branch if zero
	add x1, x1, #1      // x1++ (incrementa el contador)
	b .loop             // goto .loop (vuelve al inicio del bucle)

.end:                   // Etiqueta de finalización
	mov x0, x1          // x0 = x1 (retorna el contador = longitud)
	ret                 // return (retorna al llamador)

