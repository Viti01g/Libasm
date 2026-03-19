#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

// Prototipos de las funciones en ensamblador
size_t		ft_strlen(const char *s);
char		*ft_strcpy(char *dst, const char *src);
int			ft_strcmp(const char *s1, const char *s2);
ssize_t		ft_write(int fd, const void *buf, size_t count);
ssize_t		ft_read(int fd, void *buf, size_t count);
char		*ft_strdup(const char *s);

int main(void)
{
	printf("=== TEST FT_STRLEN ===\n");
	char *str1 = "Hello, World!";
	printf("ft_strlen(\"%s\") = %zu\n", str1, ft_strlen(str1));
	printf("   strlen(\"%s\") = %zu\n\n", str1, strlen(str1));

	printf("=== TEST FT_STRCPY ===\n");
	char dst1[50];
	char dst2[50];
	ft_strcpy(dst1, str1);
	strcpy(dst2, str1);
	printf("ft_strcpy: %s\n", dst1);
	printf("   strcpy: %s\n\n", dst2);

	printf("=== TEST FT_STRCMP ===\n");
	printf("ft_strcmp(\"abc\", \"abc\") = %d\n", ft_strcmp("abc", "abc"));
	printf("   strcmp(\"abc\", \"abc\") = %d\n", strcmp("abc", "abc"));
	printf("ft_strcmp(\"abc\", \"abd\") = %d\n", ft_strcmp("abc", "abd"));
	printf("   strcmp(\"abc\", \"abd\") = %d\n\n", strcmp("abc", "abd"));

	printf("=== TEST FT_WRITE ===\n");
	printf("ft_write: ");
	ft_write(1, "¡Hola desde ensamblador!\n", 26);
	printf("   write: ");
	write(1, "¡Hola desde C!\n", 16);
	printf("\n");

	printf("=== TEST FT_READ ===\n");
	printf("Escribe algo (ft_read): ");
	char buffer[100];
	ssize_t bytes = ft_read(0, buffer, 99);
	buffer[bytes] = '\0';
	printf("Leíste: %s\n", buffer);

	printf("=== TEST FT_STRDUP ===\n");
	char *dup = ft_strdup(str1);
	printf("ft_strdup(\"%s\") = \"%s\"\n", str1, dup);
	printf("Dirección original: %p\n", (void *)str1);
	printf("Dirección duplicada: %p\n", (void *)dup);
	free(dup);

	return (0);
}
