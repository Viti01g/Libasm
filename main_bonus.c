#include "libasm.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Colores para mejor visualización
#define GREEN "\033[0;32m"
#define BLUE "\033[0;34m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// Función de comparación para ft_list_sort
int cmp_str(char *s1, char *s2)
{
	return strcmp(s1, s2);
}

// Función para liberar datos (para ft_list_remove_if)
void free_data(void *data)
{
	// En este ejemplo usamos strings literales, no las liberamos
	(void)data;
}

// Función auxiliar para imprimir listas
void print_list(t_list *list)
{
	if (!list)
	{
		printf("(lista vacía)");
		return;
	}
	while (list)
	{
		printf("[%s]", (char *)list->data);
		if (list->next)
			printf(" → ");
		list = list->next;
	}
}

// Función auxiliar para liberar lista
void free_list(t_list *list)
{
	t_list *tmp;
	while (list)
	{
		tmp = list;
		list = list->next;
		free(tmp);
	}
}

void test_atoi_base(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║          TEST 1: FT_ATOI_BASE                 ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n\n");
	
	printf(BLUE "📌 Conversión en binario:\n" RESET);
	printf("   ft_atoi_base(\"101010\", \"01\") = %d\n", 
		ft_atoi_base("101010", "01"));
	printf("   Esperado: 42 (binario)\n\n");
	
	printf(BLUE "📌 Conversión en decimal:\n" RESET);
	printf("   ft_atoi_base(\"42\", \"0123456789\") = %d\n",
		ft_atoi_base("42", "0123456789"));
	printf("   Esperado: 42 (decimal)\n\n");
	
	printf(BLUE "📌 Conversión en hexadecimal:\n" RESET);
	printf("   ft_atoi_base(\"2a\", \"0123456789abcdef\") = %d\n",
		ft_atoi_base("2a", "0123456789abcdef"));
	printf("   ft_atoi_base(\"FF\", \"0123456789ABCDEF\") = %d\n",
		ft_atoi_base("FF", "0123456789ABCDEF"));
	printf("   Esperado: 42 y 255 (hexadecimal)\n\n");
	
	printf(BLUE "📌 Con signo negativo:\n" RESET);
	printf("   ft_atoi_base(\"-101010\", \"01\") = %d\n",
		ft_atoi_base("-101010", "01"));
	printf("   Esperado: -42\n\n");
	
	printf(BLUE "📌 Con espacios y signo:\n" RESET);
	printf("   ft_atoi_base(\"   +42\", \"0123456789\") = %d\n",
		ft_atoi_base("   +42", "0123456789"));
	printf("   ft_atoi_base(\"  \\t  -2a\", \"0123456789abcdef\") = %d\n",
		ft_atoi_base("  \t  -2a", "0123456789abcdef"));
	printf("   Esperado: 42 y -42\n\n");
	
	printf(BLUE "📌 Bases inválidas (deben retornar 0):\n" RESET);
	printf("   ft_atoi_base(\"42\", \"0112\") = %d (base con duplicados)\n",
		ft_atoi_base("42", "0112"));
	printf("   ft_atoi_base(\"42\", \"1\") = %d (base de un solo carácter)\n",
		ft_atoi_base("42", "1"));
	printf("   ft_atoi_base(\"42\", \"01+\") = %d (base con +)\n",
		ft_atoi_base("42", "01+"));
	printf("   ft_atoi_base(\"42\", \"01-\") = %d (base con -)\n",
		ft_atoi_base("42", "01-"));
	printf("   ft_atoi_base(\"42\", \"0 1\") = %d (base con espacio)\n",
		ft_atoi_base("42", "0 1"));
	printf("   Todos deben ser: 0\n\n");
	
	printf(GREEN "✅ Test de ft_atoi_base completado\n" RESET);
}

void test_list_push_front(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║       TEST 2: FT_LIST_PUSH_FRONT              ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n\n");
	
	t_list *list = NULL;
	
	printf(BLUE "📌 Lista inicial: " RESET);
	print_list(list);
	printf("\n\n");
	
	printf(YELLOW "➤ Haciendo push de 'tercero'...\n" RESET);
	ft_list_push_front(&list, "tercero");
	printf("   Lista: ");
	print_list(list);
	printf("\n\n");
	
	printf(YELLOW "➤ Haciendo push de 'segundo'...\n" RESET);
	ft_list_push_front(&list, "segundo");
	printf("   Lista: ");
	print_list(list);
	printf("\n\n");
	
	printf(YELLOW "➤ Haciendo push de 'primero'...\n" RESET);
	ft_list_push_front(&list, "primero");
	printf("   Lista: ");
	print_list(list);
	printf("\n\n");
	
	printf(BLUE "📌 Resultado final:\n" RESET);
	printf("   Los elementos se añaden al INICIO de la lista\n");
	printf("   Lista final: ");
	print_list(list);
	printf("\n\n");
	
	free_list(list);
	printf(GREEN "✅ Test de ft_list_push_front completado\n" RESET);
}

void test_list_size(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║         TEST 3: FT_LIST_SIZE                  ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n\n");
	
	t_list *list = NULL;
	
	printf(BLUE "📌 Tamaño de lista vacía:\n" RESET);
	printf("   ft_list_size(NULL) = %d\n", ft_list_size(list));
	printf("   Esperado: 0\n\n");
	
	printf(YELLOW "➤ Añadiendo 1 elemento...\n" RESET);
	ft_list_push_front(&list, "uno");
	printf("   Lista: ");
	print_list(list);
	printf("\n   Tamaño: %d (esperado: 1)\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Añadiendo 2 elementos más...\n" RESET);
	ft_list_push_front(&list, "dos");
	ft_list_push_front(&list, "tres");
	printf("   Lista: ");
	print_list(list);
	printf("\n   Tamaño: %d (esperado: 3)\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Añadiendo 2 elementos más...\n" RESET);
	ft_list_push_front(&list, "cuatro");
	ft_list_push_front(&list, "cinco");
	printf("   Lista: ");
	print_list(list);
	printf("\n   Tamaño: %d (esperado: 5)\n\n", ft_list_size(list));
	
	free_list(list);
	printf(GREEN "✅ Test de ft_list_size completado\n" RESET);
}

void test_list_sort(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║         TEST 4: FT_LIST_SORT                  ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n\n");
	
	t_list *list = NULL;
	
	// Crear lista desordenada
	ft_list_push_front(&list, "zeta");
	ft_list_push_front(&list, "alpha");
	ft_list_push_front(&list, "delta");
	ft_list_push_front(&list, "bravo");
	ft_list_push_front(&list, "echo");
	ft_list_push_front(&list, "charlie");
	
	printf(BLUE "📌 Lista ANTES de ordenar:\n" RESET);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d elementos\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Ordenando lista alfabéticamente...\n" RESET);
	ft_list_sort(&list, (int (*)())cmp_str);
	
	printf(BLUE "📌 Lista DESPUÉS de ordenar:\n" RESET);
	printf("   ");
	print_list(list);
	printf("\n   (orden alfabético ascendente)\n\n");
	
	// Otra prueba con números
	free_list(list);
	list = NULL;
	ft_list_push_front(&list, "9");
	ft_list_push_front(&list, "3");
	ft_list_push_front(&list, "7");
	ft_list_push_front(&list, "1");
	ft_list_push_front(&list, "5");
	
	printf(BLUE "📌 Otra prueba - Lista numérica ANTES:\n" RESET);
	printf("   ");
	print_list(list);
	printf("\n\n");
	
	ft_list_sort(&list, (int (*)())cmp_str);
	
	printf(BLUE "📌 Lista numérica DESPUÉS:\n" RESET);
	printf("   ");
	print_list(list);
	printf("\n\n");
	
	free_list(list);
	printf(GREEN "✅ Test de ft_list_sort completado\n" RESET);
}

void test_list_remove_if(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║       TEST 5: FT_LIST_REMOVE_IF               ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n\n");
	
	t_list *list = NULL;
	
	// Crear lista
	ft_list_push_front(&list, "seis");
	ft_list_push_front(&list, "cinco");
	ft_list_push_front(&list, "cuatro");
	ft_list_push_front(&list, "tres");
	ft_list_push_front(&list, "dos");
	ft_list_push_front(&list, "uno");
	
	printf(BLUE "📌 Lista inicial:\n" RESET);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Eliminando 'tres'...\n" RESET);
	ft_list_remove_if(&list, "tres", (int (*)())cmp_str, free_data);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Eliminando 'uno' (primer elemento)...\n" RESET);
	ft_list_remove_if(&list, "uno", (int (*)())cmp_str, free_data);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Eliminando 'seis' (último elemento)...\n" RESET);
	ft_list_remove_if(&list, "seis", (int (*)())cmp_str, free_data);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d\n\n", ft_list_size(list));
	
	printf(YELLOW "➤ Intentando eliminar 'siete' (no existe)...\n" RESET);
	ft_list_remove_if(&list, "siete", (int (*)())cmp_str, free_data);
	printf("   ");
	print_list(list);
	printf("\n   Tamaño: %d (sin cambios)\n\n", ft_list_size(list));
	
	free_list(list);
	printf(GREEN "✅ Test de ft_list_remove_if completado\n" RESET);
}

void show_menu(void)
{
	printf("\n");
	printf("╔════════════════════════════════════════════════╗\n");
	printf("║                                                ║\n");
	printf("║         TESTS INTERACTIVOS - BONUS            ║\n");
	printf("║              PROYECTO LIBASM                  ║\n");
	printf("║                                                ║\n");
	printf("╚════════════════════════════════════════════════╝\n");
	printf("\n");
	printf("  1️⃣  - Test ft_atoi_base\n");
	printf("  2️⃣  - Test ft_list_push_front\n");
	printf("  3️⃣  - Test ft_list_size\n");
	printf("  4️⃣  - Test ft_list_sort\n");
	printf("  5️⃣  - Test ft_list_remove_if\n");
	printf("  6️⃣  - Ejecutar TODOS los tests\n");
	printf("  0️⃣  - Salir\n");
	printf("\n");
	printf("Selecciona una opción: ");
}

int main(void)
{
	int choice;
	
	while (1)
	{
		show_menu();
		if (scanf("%d", &choice) != 1)
		{
			printf("Error de lectura\n");
			break;
		}
		
		// Limpiar buffer
		while (getchar() != '\n');
		
		switch (choice)
		{
			case 1:
				test_atoi_base();
				break;
			case 2:
				test_list_push_front();
				break;
			case 3:
				test_list_size();
				break;
			case 4:
				test_list_sort();
				break;
			case 5:
				test_list_remove_if();
				break;
			case 6:
				test_atoi_base();
				test_list_push_front();
				test_list_size();
				test_list_sort();
				test_list_remove_if();
				printf("\n");
				printf("╔════════════════════════════════════════════════╗\n");
				printf("║                                                ║\n");
				printf("║   ✅ TODOS LOS TESTS COMPLETADOS ✅           ║\n");
				printf("║                                                ║\n");
				printf("╚════════════════════════════════════════════════╝\n");
				break;
			case 0:
				printf("\n👋 ¡Hasta luego!\n\n");
				return (0);
			default:
				printf("\n❌ Opción inválida\n");
		}
		
		printf("\n");
		printf("Presiona ENTER para continuar...");
		getchar();
	}
	
	return (0);
}
