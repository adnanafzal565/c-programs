void search_password(const char *filename, const char *search)
{
    FILE *file = fopen(filename, "r");
    char line[1024];
    printf("\n");

    while (fgets(line, sizeof line, file) != NULL)
    {
        char domain[100], email[100], password[100];
        sscanf(line, "%99[^,],%99[^,],%99[^\n]", domain, email, password);

        if (strstr(domain, search) != NULL || strstr(email, search) != NULL)
            printf("%s,%s,%s\n", domain, email, password);
    }

    fclose(file);
}

void list_passwords(const char *filename)
{
    FILE *file = fopen(filename, "r");
    char line[1024];
    printf("\n");
    
    while (fgets(line, sizeof line, file) != NULL)
        printf("%s\n", line);

    fclose(file);
}

void save_password_in_file(const char *filename, const char *domain, const char *email, const char *password)
{
    FILE *file = fopen(filename, "a");
    fprintf(file, "%s,%s,%s\n", domain, email, password);
    fclose(file);
}

char *generate()
{
    char alphabets[] = {'a', 'b', 'c', 'd', 'e', 'f',  'g',  'h',  'i',  'j',  'k',  'l',  'm',  'n',  'o',  'p',  'q',  'r',  's',  't',  'u',  'v',  'w',  'x',  'y',  'z'};
    int length_alphabets = sizeof(alphabets);
    
    char special_characters[] = {'+', '-', '=', '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '~'};
    int length_special_characters = sizeof(special_characters);

    int num_chars = read_number("Enter number of characters (1-100)", 1, 100);
    bool is_uppercase = read_number("Include uppercase (0 = No, 1 = Yes)", 0, 1);
    bool is_digit = read_number("Include digits (0 = No, 1 = Yes)", 0, 1);
    bool is_special_character = read_number("Include special characters (0 = No, 1 = Yes)", 0, 1);

    char *str = malloc(num_chars + 1);
    int a, random_number;

    for (a = 0; a < num_chars; a++)
    {
        char ch;
        bool has_duplicate = false;
        do
        {
            int index = rand() % length_alphabets;
            ch = alphabets[index];

            if (is_uppercase)
            {
                random_number = rand() % 10;
                if (random_number < 5)
                    ch = toupper(alphabets[index]);
            }

            if (is_digit)
            {
                random_number = rand() % 10;
                if (random_number < 5)
                    ch = (rand() % 10) + '0';
            }

            if (is_special_character)
            {
                random_number = rand() % 10;
                if (random_number < 5)
                {
                    int index_special_character = rand() % length_special_characters;
                    ch = special_characters[index_special_character];
                }
            }

            has_duplicate = strchr(str, ch) != NULL;
        } while (has_duplicate);

        str[a] = ch;
    }

    str[num_chars] = '\0';
    printf("\n%s\n\n", str);

    return str;
}