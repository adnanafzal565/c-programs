void display_time(long total_seconds)
{
    long hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;

    printf("\r%02ld:%02d:%02d", hours, minutes, seconds);
    fflush(stdout);
}

void print_time(long total_seconds)
{
    long hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;

    printf("%02ld:%02d:%02d", hours, minutes, seconds);
}

void add_lap(size_t *lap_count, long **laps, long start_time)
{
    long elapsed_seconds = (long) difftime(time(NULL), start_time);
    long *new_laps = realloc(*laps, (*lap_count + 1) * sizeof (long));

    if (new_laps == NULL)
    {
        perror("realloc");
        return;
    }

    *laps = new_laps;
    (*laps)[*lap_count] = elapsed_seconds;
    (*lap_count)++;
}

void show_laps(size_t lap_count, long *laps)
{
    printf("\nLap\tDuration\tTotal\n");
    long previous_elapsed = 0;
    for (size_t a = 0; a < lap_count; a++)
    {
        long split_seconds = laps[a] - previous_elapsed;
        printf("%zu\t", (a + 1));
        print_time(split_seconds);

        printf("\t");
        print_time(laps[a]);
        printf("\n");

        previous_elapsed = laps[a];
    }
}

void timer()
{
    int total_seconds = read_number("Etner time in seconds", 1, INT_MAX);
    for (int a = total_seconds; a > 0; a--)
    {
        display_time(a);
        sleep(1);
    }
    display_time(0);
}

void stopwatch()
{
    time_t start_time = time(NULL);
    struct termios original_terminal;
    struct termios stopwatch_terminal;

    long *laps = NULL;
    size_t lap_count = 0;
    int running = 1;

    if (tcgetattr(STDIN_FILENO, &original_terminal) == -1)
    {
        perror("tcgetaddr");
        return;
    }

    stopwatch_terminal = original_terminal;
    stopwatch_terminal.c_lflag &= ~(ICANON | ECHO);

    stopwatch_terminal.c_cc[VMIN] = 1;
    stopwatch_terminal.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &stopwatch_terminal) == -1)
    {
        perror("tcsetattr");
        return;
    }

    display_time(0);

    while (running)
    {
        struct timeval timeout;
        fd_set read_fds;

        FD_ZERO(&read_fds);
        FD_SET(STDIN_FILENO, &read_fds);
        
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;
        
        int result = select(STDIN_FILENO + 1, &read_fds, NULL, NULL, &timeout);

        if (result < 0)
        {
            if (errno == EINTR)
                continue;

            perror("select");
            break;
        }

        if (result > 0 && FD_ISSET(STDIN_FILENO, &read_fds))
        {
            char key;
            if (read(STDIN_FILENO, &key, 1) != 1)
                break;

            if (key == '\r' || key == '\n')
            {
                running = 1;
                add_lap(&lap_count, &laps, start_time);
                show_laps(lap_count, laps);
                break;
            }

            if (key == 'L' || key == 'l')
            {
                add_lap(&lap_count, &laps, start_time);
                show_laps(lap_count, laps);

                long current_seconds = (long) difftime(time(NULL), start_time);
                display_time(current_seconds);
            }
        }
        else
        {
            long elapsed_seconds = (long) difftime(time(NULL), start_time);
            display_time(elapsed_seconds);
        }
    }

    if (tcsetattr(STDIN_FILENO, TCSANOW, &original_terminal) == -1)
        perror("tcsetattr");

    long final_seconds = (long) difftime(time(NULL), start_time);
    display_time(final_seconds);
    free(laps);
}