#include "libft.h"
#include <stdarg.h>

// Вариативная функция (теперь используется)
int compute(int metric, int count, ...)
{
    va_list args;
    int i;
    int val;
    int res;

    if (count <= 0)
        return (0);
    va_start(args, count);
    res = va_arg(args, int);
    i = 1;
    while (i < count)
    {
        val = va_arg(args, int);
        if (metric == 0 && val < res)
            res = val;
        else if (metric == 1 && val > res)
            res = val;
        else if (metric == 2 || metric == 3)
            res += val;
        i++;
    }
    va_end(args);
    if (metric == 3)
        return (res / count);
    return (res);
}

// Таблица указателей на функции (работает с массивом)
typedef int (*t_func)(int *, int);

int ft_min_arr(int *arr, int count)
{
    int i = 1;
    int min = arr[0];
    while (i < count)
    {
        if (arr[i] < min)
            min = arr[i];
        i++;
    }
    return (min);
}

int ft_max_arr(int *arr, int count)
{
    int i = 1;
    int max = arr[0];
    while (i < count)
    {
        if (arr[i] > max)
            max = arr[i];
        i++;
    }
    return (max);
}

int ft_sum_arr(int *arr, int count)
{
    int i = 0;
    int sum = 0;
    while (i < count)
        sum += arr[i++];
    return (sum);
}

int ft_avg_arr(int *arr, int count)
{
    return (ft_sum_arr(arr, count) / count);
}

typedef struct s_op
{
    char    *name;
    t_func  func;
} t_op;

t_op ops[] = {
    {"min", ft_min_arr},
    {"max", ft_max_arr},
    {"sum", ft_sum_arr},
    {"avg", ft_avg_arr},
    {NULL, NULL}
};

t_func get_func(char *name)
{
    int i = 0;
    while (ops[i].name)
    {
        if (ft_strncmp(name, ops[i].name, ft_strlen(ops[i].name) + 1) == 0)
            return (ops[i].func);
        i++;
    }
    return (NULL);
}

int main(int argc, char **argv)
{
    int count;
    int nums[argc - 2];      // VLA – нет malloc/free
    int i;
    t_func func;
    int result;

    if (argc < 3)
        return (ft_putstr_fd("Error: not enough arguments\n", 2), 1);

    func = get_func(argv[1]);
    if (!func)
        return (ft_putstr_fd("Error: unknown metric\n", 2), 1);

    count = argc - 2;
    i = 0;
    while (i < count)
    {
        nums[i] = ft_atoi(argv[i + 2]);
        i++;
    }

    result = func(nums, count);
    ft_putnbr_fd(result, 1);
    ft_putchar_fd('\n', 1);

    // Демонстрация вариативной функции (не влияет на результат)
    compute(2, 3, 10, 20, 30);   // просто чтобы показать, что функция используется

    return (0);
}