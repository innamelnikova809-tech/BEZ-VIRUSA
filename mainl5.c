#include <stdint.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    double left;
    double right;
    double step;
    uint32_t points;
    char group[32];
    char student[96];
} Input;

double function(double x)
{
    return (x + 100.0) * sin(x / 5.0) - 5.0 * (x - 10.0) - 2100.0;
}

int read_input(const char *filename, Input *input)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror(filename);
        return 0;
    }

    long points;
    int fields = fscanf(file, "%lf%lf%ld%lf %31[^\r\n] %95[^\r\n]",
                        &input->left, &input->right, &points, &input->step,
                        input->group, input->student);
    int parsed = fields == 6;
    fclose(file);

    if (!parsed || !isfinite(input->left) || !isfinite(input->right) ||
        input->left > input->right || !isfinite(input->step) || input->step <= 0.0 ||
        points < 1 || points > 100000) {
        fputs("Invalid 5lab.txt format or values.\n", stderr);
        return 0;
    }

    double last = input->left + (points - 1) * input->step;
    double tolerance = 1e-9 * (1.0 + fabs(input->right));
    if (!isfinite(last) || last - input->right > tolerance ||
        input->right - last >= input->step + tolerance ||
        !isfinite(function(input->left)) || !isfinite(function(input->right))) {
        fputs("The point count or step does not match the interval.\n", stderr);
        return 0;
    }
    input->points = (uint32_t)points;
    return 1;
}

int write_files(const Input *input)
{
    FILE *text = fopen("table.txt", "w");
    if (text == NULL) {
        perror("table.txt");
        return 0;
    }

    FILE *binary = fopen("table.bin", "wb");
    if (binary == NULL) {
        perror("table.bin");
        fclose(text);
        return 0;
    }

    int ok = fprintf(text, "%11s %28s %28s\n", "Point", "x", "f(x)") >= 0;
    ok = ok && fwrite(&input->points, sizeof input->points, 1, binary) == 1;
    for (uint32_t i = 0; i < input->points && ok; ++i) {
        double x = fmin(input->left + i * input->step, input->right);
        double pair[] = {x, function(x)};
        ok = fprintf(text, "%11u %28.10g %28.10g\n", (unsigned)i + 1,
                     pair[0], pair[1]) >= 0;
        ok = ok && fwrite(pair, sizeof *pair, 2, binary) == 2;
    }
    ok = ok && fprintf(text, "\nGroup: %s\nStudent: %s\n",
                       input->group, input->student) >= 0;

    int text_status = fclose(text);
    int binary_status = fclose(binary);
    if (!ok || text_status != 0 || binary_status != 0) {
        fputs("Cannot finish writing the output files.\n", stderr);
        return 0;
    }
    return 1;
}

double *read_table(uint32_t *points)
{
    FILE *file = fopen("table.bin", "rb");
    if (file == NULL) {
        perror("table.bin");
        return NULL;
    }

    if (fread(points, sizeof *points, 1, file) != 1 ||
        *points < 1 || *points > 100000) {
        fclose(file);
        return NULL;
    }

    size_t count = (size_t)*points * 2;
    double *table = malloc(count * sizeof *table);
    int ok = table != NULL && fread(table, sizeof *table, count, file) == count;

    ok = ok && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!ok) {
        free(table);
        return NULL;
    }
    return table;
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Input input = {0};
    if (!read_input("5lab.txt", &input) || !write_files(&input)) {
        return 1;
    }

    uint32_t points;
    double *table = read_table(&points);
    if (table == NULL) {
        fputs("Cannot read table.bin.\n", stderr);
        return 1;
    }

    printf("Data from table.bin (%u points)\n", (unsigned)points);
    printf("%11s %28s %28s\n", "Point", "x", "f(x)");
    for (uint32_t i = 0; i < points; ++i) {
        printf("%11u %28.10g %28.10g\n", (unsigned)i + 1,
               table[2 * i], table[2 * i + 1]);
    }
    printf("Group: %s\nStudent: %s\n", input.group, input.student);

    free(table);
    return 0;
}
