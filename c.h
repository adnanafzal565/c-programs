#define PI 3.14159

struct Node
{
    struct Node *next;
    struct Node *previous;
    int data;
};

typedef struct
{
    int x;
    int y;
} User;

void math_expressions()
{
	double u = 10;
	double v = 20;
	double w = 30;

	double answer = sqrt(u + v) * (w * w);
	printf("Answer: %.2f\n", answer);

	double x = 20;
	double y = 10;

	double difference = x - y;
	answer = sqrt(difference * difference * difference);
	printf("Answer: %.2f\n", answer);
}

void calculate_gross_salary()
{
	double hours;
	double hourly_rate;

	printf("Enter hours worked: ");
	scanf("%lf", &hours);

	printf("Enter hourly rate: ");
	scanf("%lf", &hourly_rate);

	double salary = hours * hourly_rate;
	printf("Salary: %.2f\n", salary);
}

void calculate_area_circumference()
{
	double radius;
	
	printf("Enter radius: ");
	scanf("%lf", &radius);

	double area = PI * (radius * radius);
	double circumference = 2 * PI * radius;

	printf("Area: %.4f\n", area);
	printf("Circumference: %.4f\n", circumference);
}

void read_file(char *file_name)
{
    FILE *file = fopen(file_name, "r");
    char *c = NULL;
    size_t line_buf_size = 0;

    ssize_t line_size = getline(&c, &line_buf_size, file);

    while (line_size >= 0)
    {
        printf("%s\n", c);
        line_size = getline(&c, &line_buf_size, file);
    }

    free(c);
    c = NULL;
    fclose(file);
}

void reverse_list(struct Node **head)
{
    struct Node *iterator = *head;
    struct Node *previous = NULL;
    struct Node *next = NULL;

    while (iterator != NULL)
    {
        next = iterator->next;
        iterator->next = previous;
        previous = iterator;
        iterator = next;
    }

    *head = previous;
}

void insert_at_position(struct Node **head, int data, size_t position)
{
    struct Node **next = head;

    for (size_t a = 0; a < position && *next != NULL; a++)
    {
        next = &(*next)->next;
    }

    struct Node *new_node = malloc(sizeof *new_node);
    if (new_node == NULL)
        return;

    new_node->data = data;
    new_node->next = *next;
    *next = new_node;
}

void insert_at_end(struct Node **head, int data)
{
    struct Node *new_node = malloc(sizeof *new_node);

    if (head == NULL)
    {
        return;
    }

    new_node->next = NULL;
    new_node->previous = NULL;
    new_node->data = data;

    if (*head == NULL)
    {
        *head = new_node;
        return;
    }

    struct Node *i = *head;

    while (i->next != NULL)
        i = i->next;

    i->next = new_node;
    new_node->previous = i;
}

void insert_at_beginning(struct Node **head, int data)
{
    struct Node *new_node;
    
    if (head == NULL)
    {
        return;
    }

    new_node = malloc(sizeof *new_node);
    new_node->next = NULL;
    new_node->previous = NULL;
    new_node->data = data;

    if (*head != NULL)
    {
        new_node->next = *head;
        (*head)->previous = new_node;
    }

    *head = new_node;
}

void print_list(struct Node *head)
{
    struct Node *i;
    for (i = head; i != NULL; i = i->next)
        printf("%d\n", i->data);
}

char *get_file_name(char *path)
{
    char *c = strrchr(path, '/');
    if (c != NULL)
    {
        return c + 1;
    }
    return NULL;
}

const char *name_for_value()
{
    const char *names[] = { "zero", "one", "two", "three" };
    return names[2];
}

void bit_pattern()
{
    int u = 10;
    int i, x, word;
    unsigned mask = 1;

    word = CHAR_BIT * sizeof(int);
    mask = mask << (word - 1);
    for(i = 1; i <= word; i++)
    {
        x = (u & mask) ? 1 : 0;
        printf("%d", x);
        mask >>= 1;
    }
}

void write_even_odd_file()
{
    FILE *even, *odd;
    int n = 10;

    even = fopen("even.txt", "w");
    odd = fopen("odd.txt", "w");

    for (int a = 1; a <= n; a++)
    {
        if (a % 2 == 0)
        {
            fprintf(even, "%d\n", a);
        }
        else
        {
            fprintf(odd, "%d\n", a);
        }
    }

    fclose(even);
    fclose(odd);
}
