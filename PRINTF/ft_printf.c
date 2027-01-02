#include <stdarg.h>
#include <unistd.h>
#include <stdio.h>

void printer(const char *s, int len, int *count)
{
	int written;

	if (*count == -1)
		return ;
	written = write(1, s, len);
	if (written == -1)
		*count = -1;
	else
		*count += written;
}

void division(long d, int *count)
{
	char cd;
	if (d > 9)
		division(d / 10, count);
	cd = (d % 10) + '0';
	printer(&cd, 1, count);
}

void hexa_division(unsigned long nx, int *count, char *base)
{
	if (nx > 15)
		hexa_division(nx / 16, count, base);
	nx %= 16;
	printer(&base[nx], 1, count);
}

void cnvrt_hexadecimal(va_list args, int *count, char *base)
{
	unsigned int nx = va_arg(args, unsigned int);
	hexa_division(nx, count, base);
}

void ctrlc(va_list args, int *count)
{
	char chr = va_arg(args, int);
	printer(&chr, 1, count);
}

void ctrls(va_list args, int *count)
{
	int j;
	char *scnd_str = va_arg(args, char *);

	j = 0;
	if (scnd_str == NULL)
		scnd_str = "(null)";
	while (scnd_str[j] != '\0')
	{
		printer(&scnd_str[j], 1, count);
		j++;
	}
}

void ctrld(va_list args, int *count)
{
	long d;

	d = va_arg(args, int);
	if (d < 0)
	{
		char sign;

		sign = '-';
		printer(&sign, 1, count);
		d = -d;
	}
	division(d, count);
}

void ctrlu(va_list args, int *count)
{
	unsigned int un = va_arg(args, unsigned int);
	division(un, count);
}
void ctrlp(va_list args, int *count)
{
	unsigned long pn = va_arg(args,unsigned long);
	if (!pn)
	{
		printer("(nil)", 5, count);
		return;
	}
	printer("0x", 2, count);
	hexa_division(pn,count,"0123456789abcdef");
}

void ctrlxX(va_list args, int *count, int isUpper)
{
	char *upperBase = "0123456789ABCDEF";
	char *lowerBase = "0123456789abcdef";
	if (isUpper)
		cnvrt_hexadecimal(args, count, upperBase);
	if (!isUpper)
		cnvrt_hexadecimal(args, count, lowerBase);
}

int generall_controller(va_list args, const char *str, int *count)
{
	va_list copy;
	va_copy(copy,args);
	int i;
	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '%')
		{
			if (str[i + 1] == '\0')
			{
				va_end(copy);
				return (-1);
			}
			else if (str[i + 1] == 'c')
				ctrlc(copy, count);
			else if (str[i + 1] == 's')
				ctrls(copy, count);
			else if (str[i + 1] == 'd' || str[i + 1] == 'i')
				ctrld(copy, count);
			else if (str[i + 1] == 'u')
				ctrlu(copy, count);
			else if (str[i + 1] == 'p')
				ctrlp(copy, count);
			else if (str[i + 1] == 'x')
				ctrlxX(copy, count, 0);
			else if (str[i + 1] == 'X')
				ctrlxX(copy, count, 1);
			else if (str[i + 1] == '%')
			{
				printer(&str[i + 1], 1, count);
			}
			else
			{
				printer(&str[i], 2, count);
			}
			i += 2;
		}
		else
		{
			printer(&str[i], 1, count);
			i++;
		}
	}
	va_end(copy);
	return (0);
}

int ft_printf(const char *str, ...)
{
	va_list args;
	va_start(args, str);
	int count;

	count = 0;
	if (generall_controller(args, str, &count) == -1)
	{
		va_end(args);
		return (-1);
	}
	va_end(args);
	return (count);
}

int main()
{
	printf("\n%d\n", ft_printf("%s\n", "--------%s-----------"));
	printf("\n%d\n", ft_printf("%s\n", NULL));
	printf("\n%d\n", ft_printf("%s\n", "Hikmet"));
	printf("\n%d\n", ft_printf("%s\n", "Hikmet AKGUN"));
	printf("\n%d\n", ft_printf("%s\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%%s\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%%%s\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%%s%\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%s\n", "--------%% and %%%-----------"));
	printf("\n%d\n", ft_printf("%%%\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%%\n", "Hikmet\0AKGUN"));
	printf("\n%d\n", ft_printf("%s\n", "--------%u-----------"));
	printf("\n%d\n", ft_printf("%u\n", -424));
	printf("\n%d\n", ft_printf("%u\n", 42));
	printf("\n%d\n", ft_printf("%u\n", -1));
	printf("\n%d\n", ft_printf("%u\n", 0u));
	printf("\n%d\n", ft_printf("%s\n", "--------%xX-----------"));
	printf("\n%d\n", ft_printf("%x\n", 255));
	printf("\n%d\n", ft_printf("%X\n", 255));
	printf("\n%d\n", ft_printf("String'de Turkce karakter kontrolu : %s", "Hikşmet"));
	printf("%s\n","Hİkşmet");
	printf("\n%s\n","--------%p-----------");
	char *myName = "Hikmet";
	char *ptrName;
	ptrName = myName;
	printf("%d\n", ft_printf("%p\n", ptrName));
	printf("%p\n",ptrName);
	printf("pointer + null kontrolü :\n");
	printf("%p\n",NULL);
	ft_printf("%p\n",NULL);
	printf("\n");
	printf("%d\n",printf("%p",NULL));
	printf("%d\n",ft_printf("%p",NULL));
	printf("\n");
	return (0);
}
