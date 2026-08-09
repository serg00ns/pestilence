NAME := Pestilence
CC := cc

CPPFLAGS := -D_POSIX_C_SOURCE=200809L -D_FORTIFY_SOURCE=2
CFLAGS := -std=c11 -O2 -Wall -Wextra -Werror -Wpedantic \
	-Wconversion -Wshadow -Wformat=2 -Wstrict-prototypes \
	-Wmissing-prototypes -Wundef -Wvla -fstack-protector-all \
	-MMD -MP
LDFLAGS := -Wl,-z,relro,-z,now,-z,noexecstack

SRCS := main.c folders.c
OBJS := $(SRCS:.c=.o)
DEPS := $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(DEPS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

run: all
	./$(NAME)

-include $(DEPS)

.PHONY: all clean fclean re run
