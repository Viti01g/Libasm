NAME = libasm.a
BONUS_FLAG = .bonus

# Archivos fuente en ensamblador
ASM_SOURCES = ft_strlen.s \
              ft_strcpy.s \
              ft_strcmp.s \
              ft_write.s \
              ft_read.s \
              ft_strdup.s

ASM_OBJECTS = $(ASM_SOURCES:.s=.o)

# Bonus
BONUS_SOURCES = ft_atoi_base_bonus.s \
                ft_list_push_front_bonus.s \
                ft_list_size_bonus.s \
                ft_list_sort_bonus.s \
                ft_list_remove_if_bonus.s

BONUS_OBJECTS = $(BONUS_SOURCES:.s=.o)

# Compilador de ensamblador
AS = as
# Flags para macOS ARM64 (Apple Silicon)
ASFLAGS = 

# Para crear la librería
AR = ar
ARFLAGS = rcs

$(NAME): $(ASM_OBJECTS)
	$(AR) $(ARFLAGS) $(NAME) $(ASM_OBJECTS)
	@rm -f $(BONUS_FLAG)

# Regla para compilar archivos .s a .o
%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

bonus: $(BONUS_FLAG)

$(BONUS_FLAG): $(NAME) $(BONUS_OBJECTS)
	$(AR) $(ARFLAGS) $(NAME) $(BONUS_OBJECTS)
	@touch $(BONUS_FLAG)

all: $(NAME)

clean:
	@rm -f $(ASM_OBJECTS) $(BONUS_OBJECTS)

fclean: clean
	@rm -f $(NAME) $(BONUS_FLAG)

re: fclean all

.PHONY: all clean fclean re bonus