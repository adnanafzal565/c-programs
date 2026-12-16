#define MAX_NAME_SIZE 25
#define MAX_EMAIL_SIZE 64

typedef struct {
    int id;
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
} User;

const char *filename = "users.txt";
FILE *file = NULL;

void handle_exit(int signal_number)
{
    p_running = 0;
}

void close_app()
{
    if (file)
    {
        fclose(file);
        file = NULL;
        printf("Program terminated\n");
    }
}

void delete_user()
{
    char *tmp_filename = "users.tmp";
    FILE *tmp_file = fopen(tmp_filename, "w");

    int id;
    int user_id = read_number("User ID", 1, INT_MAX);

    char line[256];
    int updated = 0;

    rewind(file);
    while (fgets(line, sizeof line, file))
    {
        if (sscanf(line, "%d", &id) == 1 && id == user_id)
        {
            updated = 1;
            continue;
        }

        fputs(line, tmp_file);
    }

    rename(tmp_filename, filename);

    remove(tmp_filename);
    fclose(tmp_file);

    if (updated == 0)
        printf("User not found.\n");
    else
        file = fopen(filename, "a+");
}

void update_user()
{
    char *tmp_filename = "users.tmp";
    FILE *tmp_file = fopen(tmp_filename, "w");
    int search_id = read_number("Enter user ID", 1, INT_MAX);

    int id;
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];
    char line[MAX_NAME_SIZE + MAX_EMAIL_SIZE + 10];
    int updated = 0;

    rewind(file);
    while (fgets(line, sizeof line, file))
    {
        if (sscanf(line, "%d", &id) == 1 && id == search_id)
        {
            char new_name[MAX_NAME_SIZE];
            char new_email[MAX_EMAIL_SIZE];

            read_line("Enter new name", new_name, sizeof new_name);
            read_line("Enter new email", new_email, sizeof new_email);

            fprintf(tmp_file, "%d,%s,%s\n", id, new_name, new_email);
            updated = 1;
        }
        else
            fputs(line, tmp_file);
    }

    fclose(file);
    fclose(tmp_file);

    if (updated == 1)
        rename(tmp_filename, filename);
    else
    {
        remove(tmp_filename);
        printf("User not found\n");
    }

    file = fopen(filename, "a+");
}

void find_user_by_email()
{
    int id;
    char name[MAX_NAME_SIZE];
    char search_email[MAX_EMAIL_SIZE];
    char email[MAX_EMAIL_SIZE];

    read_line("Enter email", search_email, sizeof search_email);

    rewind(file);
    
    while (fscanf(file, "%d,%99[^,],%99s", &id, name, email) == 3)
        if (strcasestr(email, search_email) != NULL)
            printf("ID: %d\nName: %s\nEmail: %s\n", id, name, email);
}

void find_user_by_name()
{
    int id;
    char search_name[MAX_NAME_SIZE];
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];

    read_line("Enter name", search_name, sizeof search_name);

    rewind(file);

    while (fscanf(file, "%d,%99[^,],%99s", &id, name, email) == 3)
        if (strcasestr(name, search_name) != NULL)
            printf("ID: %d\nName: %s\nEmail: %s\n", id, name, email);
}

void find_user_by_id()
{
    int search_id = read_number("Enter user ID", 1, INT_MAX);

    int id;
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];

    rewind(file);
    while (fscanf(file, "%d,%99[^,],%99s", &id, name, email) == 3)
    {
        if (id == search_id)
        {
            printf("ID: %d\nName: %s\nEmail: %s\n", id, name, email);
            break;
        }
    }
}

void list_users()
{
    int id;
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];

    rewind(file);

    while (fscanf(file, "%d,%99[^,],%99s", &id, name, email) == 3)
        printf("ID: %d\nName: %s\nEmail: %s\n", id, name, email);
}

void add_user()
{
    User user;
    int last_id = 0;
    int id = 0;
    char name[MAX_NAME_SIZE];
    char email[MAX_EMAIL_SIZE];

    rewind(file);

    while (fscanf(file, "%d,%99[^,],%99s", &id, name, email) == 3)
        last_id = id;

    last_id++;

    read_line("Enter name", user.name, sizeof user.name);
    read_line("Enter email", user.email, sizeof user.email);

    fprintf(file, "%d,%s,%s\n", last_id, user.name, user.email);
}