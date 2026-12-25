
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define USERS 5
#define MAX_BOOKS 10

long long initial_balance;
long long library_balance;
long long user_limit;
int max_price;

struct User
{
    int id;
    unsigned int seed;
    int books_borrowed;
    long long total_cost;
};

void *borrow_books(void *arg)
{
    struct User *user = (struct User *)arg;

    for (int i = 0; i < MAX_BOOKS; i++)
    {
        int price = 500 + rand_r(&user->seed) % (max_price - 500 + 1);

        if (user->total_cost + price > user_limit)
        {
            break;
        }

        if (library_balance >= price)
        {
            library_balance = library_balance - price;

            user->total_cost += price;
            user->books_borrowed++;
        }
        else
        {
            break;
        }
    }

    return NULL;
}

int main()
{
    int roll;

    printf("Enter last 4 digits of roll number: ");
    scanf("%d", &roll);

    if (roll < 0 || roll > 9999)
    {
        printf("Invalid roll number digits.\n");
        return 1;
    }

    initial_balance = (500000LL + roll) * 100;
    library_balance = initial_balance;

    user_limit = (initial_balance * 15) / 100;
    max_price = 15000 + roll;

    pthread_t threads[USERS];

    struct User users[USERS];

    srand((unsigned int)time(NULL));

    for (int i = 0; i < USERS; i++)
    {
        users[i].id = i + 1;
        users[i].seed = (unsigned int)rand() + i + 1;
        users[i].books_borrowed = 0;
        users[i].total_cost = 0;

        pthread_create(&threads[i], NULL, borrow_books, &users[i]);
    }

    for (int i = 0; i < USERS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("\n===== ONLINE LIBRARY REPORT =====\n");

    printf("Initial Library Balance: Rs. %lld\n", initial_balance);

    printf("Maximum Limit Per User: Rs. %lld\n", user_limit);

    for (int i = 0; i < USERS; i++)
    {
        printf("\nUser %d:\n", users[i].id);
        printf("Books Borrowed: %d\n", users[i].books_borrowed);
        printf("Total Cost: Rs. %lld\n", users[i].total_cost);
    }

    printf("\nRemaining Library Balance: Rs. %lld\n", library_balance);

    return 0;
}
