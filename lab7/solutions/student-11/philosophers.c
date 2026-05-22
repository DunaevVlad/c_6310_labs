#include <pthread.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

// Перечисления
typedef enum e_state
{
    THINKING,
    HUNGRY,
    EATING
} t_state;

typedef enum e_philo_flags
{
    PHILO_NONE      = 0,
    PHILO_HAS_LEFT  = 1 << 0,
    PHILO_HAS_RIGHT = 1 << 1
} t_philo_flags;

// Структура философа
typedef struct s_philosopher
{
    int             id;
    t_state         state;
    t_philo_flags   flags;
    pthread_t       thread;
    pthread_mutex_t *left_fork;
    pthread_mutex_t *right_fork;
    int             eat_count;
    int             max_meals;
} t_philosopher;

// Функции вывода, думать, есть, брать/класть вилки (аналогичны вашим)
static void print_state(t_philosopher *philo, const char *action)
{
    printf("Philosopher %d %s\n", philo->id + 1, action);
}

static void take_forks(t_philosopher *philo)
{
    if (philo->id % 2 == 0)
    {
        pthread_mutex_lock(philo->left_fork);
        philo->flags |= PHILO_HAS_LEFT;
        print_state(philo, "took left fork");
        pthread_mutex_lock(philo->right_fork);
        philo->flags |= PHILO_HAS_RIGHT;
        print_state(philo, "took right fork");
    }
    else
    {
        pthread_mutex_lock(philo->right_fork);
        philo->flags |= PHILO_HAS_RIGHT;
        print_state(philo, "took right fork");
        pthread_mutex_lock(philo->left_fork);
        philo->flags |= PHILO_HAS_LEFT;
        print_state(philo, "took left fork");
    }
}

static void put_forks(t_philosopher *philo)
{
    if (philo->flags & PHILO_HAS_LEFT)
    {
        pthread_mutex_unlock(philo->left_fork);
        philo->flags &= ~PHILO_HAS_LEFT;
    }
    if (philo->flags & PHILO_HAS_RIGHT)
    {
        pthread_mutex_unlock(philo->right_fork);
        philo->flags &= ~PHILO_HAS_RIGHT;
    }
    print_state(philo, "put forks");
}

static void think(t_philosopher *philo)
{
    philo->state = THINKING;
    print_state(philo, "is THINKING");
    usleep(500000);
}

static void eat(t_philosopher *philo)
{
    philo->state = EATING;
    print_state(philo, "is EATING");
    usleep(300000);
    philo->eat_count++;
}

static void *philosopher_routine(void *arg)
{
    t_philosopher *philo = (t_philosopher *)arg;
    usleep(philo->id * 10000); // смещение старта

    while (philo->eat_count < philo->max_meals)
    {
        think(philo);
        philo->state = HUNGRY;
        print_state(philo, "is HUNGRY");
        take_forks(philo);
        eat(philo);
        put_forks(philo);
    }
    print_state(philo, "finished eating, exiting");
    return NULL;
}

int main(void)
{
    const int           philo_count = 5;
    const int           max_meals = 5;
    pthread_mutex_t     forks[philo_count];
    t_philosopher       philosophers[philo_count];
    int                 i;

    // Инициализация мьютексов
    for (i = 0; i < philo_count; i++)
        pthread_mutex_init(&forks[i], NULL);

    // Инициализация философов
    for (i = 0; i < philo_count; i++)
    {
        philosophers[i].id = i;
        philosophers[i].state = THINKING;
        philosophers[i].flags = PHILO_NONE;
        philosophers[i].left_fork = &forks[i];
        philosophers[i].right_fork = &forks[(i + 1) % philo_count];
        philosophers[i].eat_count = 0;
        philosophers[i].max_meals = max_meals;
    }

    // Создание потоков
    for (i = 0; i < philo_count; i++)
        pthread_create(&philosophers[i].thread, NULL, philosopher_routine, &philosophers[i]);

    // Ожидание завершения
    for (i = 0; i < philo_count; i++)
        pthread_join(philosophers[i].thread, NULL);

    // Уничтожение мьютексов
    for (i = 0; i < philo_count; i++)
        pthread_mutex_destroy(&forks[i]);

    printf("All philosophers have finished eating. Program ended.\n");
    return 0;
}