#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "queue.h"

typedef struct
{
    char** lines;
    int count;
} lines_t;

void fatal(char* message)
{
    fprintf(stderr, "%s", message);
    exit(1);
}

lines_t read_lines(char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
        fatal("Could not open file\n");

    lines_t lines = { 0 };
    lines.lines = (char**)calloc(10000, sizeof(*lines.lines));

    size_t line_size = 0;
    ssize_t linelen = 0;

    while ((linelen = getline(&lines.lines[lines.count], &line_size, f)) > 0) {
        char* line = lines.lines[lines.count];
        if (line[linelen - 1] == '\n')
            line[linelen - 1] = '\0';
        lines.count++;
    }

    return lines;
}

lines_t read_input(int day, bool practice)
{
    char buf[256];
    snprintf(buf, 256, "input/%d_%s.txt", day, practice ? "practice" : "real");
    return read_lines(buf);
}

lines_t* clone_lines(lines_t* lines)
{
    lines_t* new_lines = (lines_t*)malloc(sizeof(*new_lines));
    new_lines->count = lines->count;
    new_lines->lines = (char**)malloc(sizeof(*new_lines->lines) * lines->count);
    for (int i = 0; i < lines->count; i++)
        new_lines->lines[i] = strdup(lines->lines[i]);
    return new_lines;
}

void lines_free(lines_t* lines)
{
    for (int i = 0; i < lines->count; i++)
        free(lines->lines[i]);
    free(lines);
}

int parse_rotation(char* line)
{
    int count = atoi(line + 1);
    if (line[0] == 'L')
        count = -count;
    return count;
}

void day1(void)
{
    int dial_position = 50;
    int zero_count = 0;
    int turn_zero_count = 0;

    lines_t lines = read_input(1, false);
    for (int i = 0; i < lines.count; i++) {
        printf("Dial position: %d\n", dial_position);
        char* line = lines.lines[i];
        int rotation = parse_rotation(line);

        bool to_left = rotation < 0;
        if (rotation < 0)
            rotation = -rotation;

        for (int i = 0; i < rotation; i++) {
            if (to_left)
                dial_position--;
            else
                dial_position++;

            if ((dial_position % 100) == 0)
                turn_zero_count++;
        }

        printf("Dial after rotation: %d\n", dial_position);

        if ((dial_position % 100) == 0)
            zero_count++;
    }

    printf("Final zero count is: %d\n", zero_count);
    printf("Final zero count (w/ turns) is: %d\n", turn_zero_count);
}

bool is_repeated_number(long i)
{
    char buf[128];
    snprintf(buf, 128, "%ld", i);
    int len = strlen(buf);
    if (len % 2 != 0)
        return false;

    return memcmp(buf, buf + (len / 2), len / 2) == 0;
}

bool is_repeated_number_twice(long i)
{
    char buf[128];
    snprintf(buf, 128, "%ld", i);
    int len = strlen(buf);

    for (int run = 1; run <= len / 2; run++) {
        bool is_repeated = true;
        for (char* ptr = buf + run; ptr < (buf + len); ptr += run) {
            if (memcmp(buf, ptr, run) != 0) {
                is_repeated = false;
                break;
            }
        }
        if (is_repeated) {
            return true;
        }
    }

    return false;
}

void day2(void)
{
    lines_t lines = read_input(2, false);
    char* ranges = lines.lines[0];

    char* save_ptr = NULL;
    char* save_ptr_2 = NULL;
    char* range = strtok_r(ranges, ",", &save_ptr);
    long sum_repeated = 0;
    long sum_repeated_twice = 0;
    while (range != NULL) {
        // printf("Handling range: %s\n", range);

        char* range_clone = strdup(range);
        char* from_str = strtok_r(range, "-", &save_ptr_2);
        char* to_str = strtok_r(NULL, "-", &save_ptr_2);
        long from = atol(from_str);
        long to = atol(to_str);

        for (long i = from; i <= to; i++) {
            if (is_repeated_number(i)) {
                // printf("Found repeated number: %ld in range: %s\n", i, range_clone);
                sum_repeated += i;
            }

            if (is_repeated_number_twice(i)) {
                printf("Found twice-repeated number: %ld in range: %s\n", i, range_clone);
                sum_repeated_twice += i;
            }
        }

        range = strtok_r(NULL, ",", &save_ptr);
    }

    printf("Total repeated sum (part 1): %ld\n", sum_repeated);
    printf("Total repeated sum twice (part 2): %ld\n", sum_repeated_twice);
}

int highest_joltage(char* str)
{
    int highest = 0;
    for (char* first = str; first[1] != '\0'; first++) {
        for (char* second = first + 1; *second != '\0'; second++) {
            int joltage = (*first - '0') * 10 + *second - '0';
            // printf("Calculated joltage between %c and %c to be: %d\n", *first, *second, joltage);
            if (joltage > highest) {
                highest = joltage;
            }
        }
    }
    return highest;
}

int64_t highest_joltage_12(char* str, int remaining_pos, int64_t current_sum)
{
    if (remaining_pos == 0)
        return current_sum;
    if ((int)strlen(str) < remaining_pos)
        return -1;

    int64_t highest_num = *str - '0';
    char* highest_pos = str;
    for (char* c = str; c[0] != '\0' && (int)strlen(c) >= remaining_pos; c++) {
        int64_t current_num = *c - '0';
        if (current_num > highest_num) {
            highest_num = current_num;
            highest_pos = c;
        }
    }

    return highest_joltage_12(highest_pos + 1, remaining_pos - 1, current_sum * 10 + highest_num);
}

void day3(void)
{
    lines_t lines = read_input(3, true);
    int total_joltage = 0;
    int64_t total_joltage_12 = 0;
    for (int i = 0; i < lines.count; i++) {
        int joltage = highest_joltage(lines.lines[i]);
        int64_t joltage_12 = highest_joltage_12(lines.lines[i], 12, 0);
        printf("Calculated joltage %d for line: %s\n", joltage, lines.lines[i]);
        printf("Calculated 12 joltage %lld for line: %s\n", joltage_12, lines.lines[i]);
        total_joltage += joltage;
        total_joltage_12 += joltage_12;
    }
    printf("Summed joltage (part 1): %d\n", total_joltage);
    printf("Summed joltage (part 2): %llu\n", total_joltage_12);
}

int n_adjacent(lines_t* lines, int row, int col)
{
    int count = 0;
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (r == row && c == col)
                continue;
            if (r < 0 || r >= lines->count)
                continue;
            if (c < 0 || c >= (int)strlen(lines->lines[0]))
                continue;

            char chr = lines->lines[r][c];
            if (chr == '@')
                count++;
        }
    }
    return count;
}

typedef struct {
    int r;
    int c;
} row_col_t;

int remove_paper(lines_t* lines)
{
    row_col_t* removals = (row_col_t*)calloc(lines->count * strlen(lines->lines[0]), sizeof(*removals));
    int removals_count = 0;

    for (int i = 0; i < lines->count; i++) {
        for (int j = 0; j < (int)strlen(lines->lines[0]); j++) {
            if (lines->lines[i][j] == '@') {
                int adj = n_adjacent(lines, i, j);
                if (adj < 4) {
                    removals[removals_count++] = (row_col_t) { .r = i, .c = j };
                }
            }
        }
    }

    // Process the removals afterwards.
    for (int i = 0; i < removals_count; i++) {
        row_col_t rc = removals[i];
        lines->lines[rc.r][rc.c] = 'x';
    }

    free(removals);
    return removals_count;
}

void day4(void)
{
    lines_t lines = read_input(4, false);

    int n_accessible = remove_paper(&lines);
    int n_removed = -1;
    int total_removed = n_accessible;

    while ((n_removed = remove_paper(&lines)) != 0)
        total_removed += n_removed;

    printf("Total accessible papers (part 1): %d\n", n_accessible);
    printf("Total removed papers (part 2): %d\n", total_removed);
}

typedef struct {
    uint64_t start;
    uint64_t end;
} range_t;

bool is_fresh(range_t* ranges, int ranges_count, uint64_t ingredient_id)
{
    for (int i = 0; i < ranges_count; i++) {
        range_t range = ranges[i];
        if (ingredient_id >= range.start && ingredient_id <= range.end) {
            return true;
        }
    }
    return false;
}

int range_compare(const void* a, const void* b)
{
    const range_t* a_r = (range_t*)a;
    const range_t* b_r = (range_t*)b;

    if (a_r->start == b_r->start && a_r->end == b_r->end)
        return 0;
    if (a_r->start < b_r->start)
        return -1;
    return 1;
}

void day5(void)
{
    lines_t lines = read_input(5, false);
    range_t* ranges = (range_t*)calloc(lines.count, sizeof(*ranges));
    int ranges_count = 0;
    int i = 0;

    for (i = 0; i < lines.count; i++) {
        if (strlen(lines.lines[i]) == 0)
            break;
        char* from_str = strtok(lines.lines[i], "-");
        char* to_str = strtok(NULL, "-");
        ranges[ranges_count++] = (range_t) {
            .start = strtoull(from_str, NULL, 10),
            .end = strtoull(to_str, NULL, 10),
        };
        printf("Parsed values: %llu-%llu\n", ranges[ranges_count - 1].start, ranges[ranges_count - 1].end);
    }
    i++;

    int fresh_ingredients_count = 0;
    for (; i < lines.count; i++) {
        uint64_t ingredient_id = strtoull(lines.lines[i], NULL, 10);
        if (is_fresh(ranges, ranges_count, ingredient_id)) {
            fresh_ingredients_count++;
        }
    }
    printf("Total fresh ingredients (part 1): %d\n", fresh_ingredients_count);

    qsort(ranges, ranges_count, sizeof(*ranges), range_compare);

    uint64_t all_fresh_count = 0;
    uint64_t ingredient_id = 0;
    for (i = 0; i < ranges_count; i++) {
        range_t range = ranges[i];
        if (ingredient_id > range.end) {
            // printf("Skipping range:   %15llu-%15llu (cur: %15llu). Larger than range.\n", range.start, range.end, ingredient_id);
            continue;
        }
        if (ingredient_id < range.start)
            ingredient_id = range.start;
        uint64_t count = range.end - ingredient_id + 1;
        all_fresh_count += count;
        // printf("Processing range: %15llu-%15llu (cur: %15llu). Calculated count: %15llu. Running Total: %15llu\n", range.start, range.end, ingredient_id, count, all_fresh_count);
        ingredient_id = range.end + 1;
    }

    printf("All fresh ingredients (part 2): %llu\n", all_fresh_count);
}

int64_t get_column_number(lines_t* lines, int column_offset)
{
    if (column_offset >= (int)strlen(lines->lines[0]))
        return -1;

    int64_t number = 0;
    bool found_number = false;
    for (int i = 0; i < lines->count - 1; i++) {
        char c = lines->lines[i][column_offset];
        if (c == ' ')
            continue;
        found_number = true;
        number = number * 10 + (c - '0');
    }

    return found_number ? number : -1;
}

void day6(void)
{
    lines_t lines = read_input(6, false);

    // Calculate the number of columns and allocate.
    int column_count = 0;
    char* first_line = strdup(lines.lines[0]);
    for (char* token = strtok(first_line, " "); token; token = strtok(NULL, " "))
        column_count++;
    free(first_line);
    int64_t** numbers = (int64_t**)calloc(lines.count - 1, sizeof(*numbers));

    // Parse.
    for (int i = 0; i < lines.count - 1; i++) {
        // printf("Processing line: %d: %s\n", i, lines.lines[i]);
        numbers[i] = (int64_t*)calloc(column_count, sizeof(*numbers[i]));
        int j = 0;
        char* line = strdup(lines.lines[i]);
        for (char* token = strtok(line, " "); token; token = strtok(NULL, " ")) {
            numbers[i][j] = strtoll(token, NULL, 10);
            j++;
        }
        free(line);
    }

    // Handle the calculations (part 1)
    int j = 0;
    int64_t grand_total = 0;
    char* op_line = strdup(lines.lines[lines.count - 1]);
    for (char* token = strtok(op_line, " "); token; token = strtok(NULL, " ")) {
        int64_t col_total = numbers[0][j];
        for (int i = 1; i < lines.count - 1; i++) {
            int64_t value = numbers[i][j];
            // printf("Processing value: %d\n", value);
            if (*token == '*') {
                col_total *= value;
            } else if (*token == '+') {
                col_total += value;
            }
        }
        // printf("Column total for col: %d is: %lld\n", j, col_total);
        grand_total += col_total;
        j++;
    }
    free(op_line);
    printf("Individual problem totals (part 1): %lld\n", grand_total);

    op_line = lines.lines[lines.count - 1];
    char* o = op_line;
    int64_t grand_total_p2 = 0;
    while (*o != '\0') {
        // Skip till the next operand.
        while (*o != '\0' && *o == ' ')
            o++;
        if (*o == '\0')
            break;

        int column_offset = o - op_line;
        int64_t column_number = get_column_number(&lines, column_offset);
        int64_t column_total = column_number;
        // printf("Got column number: %lld at offset: %d\n", column_number, column_offset);

        while (column_number != -1) {
            column_offset++;
            column_number = get_column_number(&lines, column_offset);
            if (column_number == -1)
                continue;
            // printf("Got column number: %lld at offset: %d\n", column_number, column_offset);
            if (*o == '+')
                column_total += column_number;
            else if (*o == '*')
                column_total *= column_number;
        }
        o++;
        grand_total_p2 += column_total;
    }
    printf("RTL problem totals (part 2): %lld\n", grand_total_p2);
}

void day7(void)
{
    lines_t lines = read_input(7, false);
    int splitters_hit = 0;
    uint64_t* paths = (uint64_t*)calloc(strlen(lines.lines[0]), sizeof(*paths));

    for (int i = 0; i < lines.count - 1; i++) {
        printf("Processing line %3d: %s Starting Paths: ", i, lines.lines[i]);
        for (int i = 0; i < (int)strlen(lines.lines[0]); i++)
            printf("%llx", paths[i]);
        printf("\n");
        uint64_t* next_paths = (uint64_t*)calloc(strlen(lines.lines[0]), sizeof(*paths));
        for (int j = 0; j < (int)strlen(lines.lines[i]); j++) {
            char c = lines.lines[i][j];
            switch (c) {
            case 'S':
                lines.lines[i + 1][j] = '|';
                next_paths[j] = 1;
                break;
            case '|':
                if (lines.lines[i + 1][j] != '^') {
                    lines.lines[i + 1][j] = '|';
                    next_paths[j] += paths[j];
                } else {
                    splitters_hit++;
                    lines.lines[i + 1][j - 1] = '|';
                    lines.lines[i + 1][j + 1] = '|';
                    next_paths[j - 1] += paths[j];
                    next_paths[j + 1] += paths[j];
                }
                break;
            }
        }
        uint64_t* old_paths = paths;
        paths = next_paths;
        free(old_paths);
    }
    printf("Final paths: ");
    for (int i = 0; i < (int)strlen(lines.lines[0]); i++)
        printf("%llx", paths[i]);
    printf("\n");

    printf("Total number of splits (part 1): %d\n", splitters_hit);

    uint64_t sum = 0;
    for (int i = 0; i < (int)strlen(lines.lines[0]); i++) {
        sum += paths[i];
    }
    printf("Total number of timelines (part 2): %llu\n", sum);
}

typedef struct {
    uint64_t x;
    uint64_t y;
    uint64_t z;
} position_t;

void position_parse(char* line, position_t* out)
{
    char* x_str = strtok(line, ",");
    char* y_str = strtok(NULL, ",");
    char* z_str = strtok(NULL, ",");

    out->x = strtoull(x_str, NULL, 10);
    out->y = strtoull(y_str, NULL, 10);
    out->z = strtoull(z_str, NULL, 10);
}

uint64_t position_distance(position_t* a, position_t* b)
{
    uint64_t result = 0;
    result += (a->x - b->x) * (a->x - b->x);
    result += (a->y - b->y) * (a->y - b->y);
    result += (a->z - b->z) * (a->z - b->z);
    return result;
}

typedef struct {
    int* position_indexes;
    int position_count;
} circuit_t;

void circuit_init(circuit_t* c, int capacity)
{
    c->position_indexes = (int*)calloc(capacity, sizeof(*c->position_indexes));
    c->position_count = 0;
}

void circuit_position_push(circuit_t* c, int position_index)
{
    c->position_indexes[c->position_count++] = position_index;
}

circuit_t* circuit_for_index(circuit_t* circuits, int circuits_count, int index)
{
    for (int i = 0; i < circuits_count; i++) {
        circuit_t* circuit = &circuits[i];
        for (int j = 0; j < circuit->position_count; j++) {
            if (circuit->position_indexes[j] == index)
                return circuit;
        }
    }
    return NULL;
}

void circuit_merge_by_index(circuit_t* circuits, int circuits_count, int a_index, int b_index)
{
    circuit_t* a_circuit = circuit_for_index(circuits, circuits_count, a_index);
    circuit_t* b_circuit = circuit_for_index(circuits, circuits_count, b_index);

    // Don't merge them if they're already on the same circuit.
    if (a_circuit == b_circuit)
        return;

    for (int i = 0; i < b_circuit->position_count; i++) {
        a_circuit->position_indexes[a_circuit->position_count++] = b_circuit->position_indexes[i];
    }
    b_circuit->position_count = 0;
}

typedef struct {
    int a_index;
    int b_index;
} connection_t;

bool connection_is_already_connected(connection_t* connections, int connections_count, int a_index, int b_index)
{
    for (int i = 0; i < connections_count; i++) {
        connection_t* conn = &connections[i];
        if (conn->a_index == a_index && conn->b_index == b_index)
            return true;
        if (conn->a_index == b_index && conn->b_index == a_index)
            return true;
    }
    return false;
}

int circuit_compare(const void* a, const void* b)
{
    circuit_t* a_c = (circuit_t*)a;
    circuit_t* b_c = (circuit_t*)b;

    return b_c->position_count - a_c->position_count;
}

void day8(void)
{
    bool is_practice = false;
    int shortest_connections_count = is_practice ? 10 : 1000;
    lines_t lines = read_input(8, is_practice);
    position_t* positions = (position_t*)calloc(lines.count, sizeof(*positions));
    circuit_t* circuits = (circuit_t*)calloc(lines.count, sizeof(*positions));
    connection_t* connections = (connection_t*)calloc(10 * lines.count, sizeof(*connections));
    int connections_count = 0;

    for (int i = 0; i < lines.count; i++) {
        position_parse(lines.lines[i], &positions[i]);
        circuit_init(&circuits[i], lines.count);
        circuit_position_push(&circuits[i], i);
        printf("Got parsed position: %llu, %llu, %llu\n", positions[i].x, positions[i].y, positions[i].z);
    }

    for (int cnt = 0; cnt < shortest_connections_count; cnt++) {
        // Find the two positions to merge assuming they aren't already directly connected.
        uint64_t best_distance = 9999999999999;
        int best_a_pos = -1;
        int best_b_pos = -1;
        for (int i = 0; i < lines.count; i++) {
            position_t* i_pos = &positions[i];
            for (int j = i + 1; j < lines.count; j++) {
                position_t* j_pos = &positions[j];
                uint64_t distance = position_distance(i_pos, j_pos);
                if (distance < best_distance && !connection_is_already_connected(connections, connections_count, i, j)) {
                    best_a_pos = i;
                    best_b_pos = j;
                    best_distance = distance;
                }
            }
        }

        // Mark the direct connection and merge the circuits (if they aren't on the same circuit).
        position_t* i_pos = &positions[best_a_pos];
        position_t* j_pos = &positions[best_b_pos];
        printf(
            "Connecting two circuits: %llu, %llu, %llu (%d) -> %llu, %llu, %llu (%d). Distance: %llu\n",
            i_pos->x, i_pos->y, i_pos->z, best_a_pos, j_pos->x, j_pos->y, j_pos->z, best_b_pos, best_distance);
        connections[connections_count++] = (connection_t) { .a_index = best_a_pos, .b_index = best_b_pos };
        circuit_merge_by_index(circuits, lines.count, best_a_pos, best_b_pos);
    }

    qsort(circuits, lines.count, sizeof(*circuits), circuit_compare);
    int total = 1;
    for (int i = 0; i < 3; i++)
        total *= circuits[i].position_count;
    printf("Three largest circuit multiplied (part 1): %d\n", total);

    while (true) {
        // Find the two positions to merge assuming they aren't already directly connected.
        uint64_t best_distance = 9999999999999;
        int best_a_pos = -1;
        int best_b_pos = -1;
        for (int i = 0; i < lines.count; i++) {
            position_t* i_pos = &positions[i];
            for (int j = i + 1; j < lines.count; j++) {
                position_t* j_pos = &positions[j];
                uint64_t distance = position_distance(i_pos, j_pos);
                if (distance < best_distance && !connection_is_already_connected(connections, connections_count, i, j)) {
                    best_a_pos = i;
                    best_b_pos = j;
                    best_distance = distance;
                }
            }
        }

        // Mark the direct connection and merge the circuits (if they aren't on the same circuit).
        position_t* i_pos = &positions[best_a_pos];
        position_t* j_pos = &positions[best_b_pos];
        printf(
            "Connecting two circuits: %llu, %llu, %llu (%d) -> %llu, %llu, %llu (%d). Distance: %llu\n",
            i_pos->x, i_pos->y, i_pos->z, best_a_pos, j_pos->x, j_pos->y, j_pos->z, best_b_pos, best_distance);
        connections[connections_count++] = (connection_t) { .a_index = best_a_pos, .b_index = best_b_pos };
        circuit_merge_by_index(circuits, lines.count, best_a_pos, best_b_pos);

        int active_circuit_count = 0;
        for (int i = 0; i < lines.count; i++)
            if (circuits[i].position_count > 0)
                active_circuit_count++;
        printf("Active circuit count: %d\n", active_circuit_count);
        if (active_circuit_count == 1)
            break;
    }

    connection_t last_conn = connections[connections_count - 1];
    uint64_t mult = positions[last_conn.a_index].x * positions[last_conn.b_index].x;
    printf("Last connection made was: %d to %d\n", last_conn.a_index, last_conn.b_index);
    printf("Last two junction boxes multiplied (part 2): %llu\n", mult);
}

typedef struct {
    int x;
    int y;
} position2_t;

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} color_t;

bool is_valid_line(int a_x, int a_y, int b_x, int b_y, uint8_t** board)
{
    int outside_color = 200;
    int x_min = a_x > b_x ? b_x : a_x;
    int x_max = a_x > b_x ? a_x : b_x;
    int y_min = a_y > b_y ? b_y : a_y;
    int y_max = a_y > b_y ? a_y : b_y;
    for (int i = x_min; i <= x_max; i++)
        for (int j = y_min; j <= y_max; j++)
            if (board[i][j] == outside_color)
                return false;
    return true;
}

bool is_valid_rect(position2_t* a, position2_t* b, uint8_t** board)
{
    int x_min = a->x > b->x ? b->x : a->x;
    int x_max = a->x > b->x ? a->x : b->x;
    int y_min = a->y > b->y ? b->y : a->y;
    int y_max = a->y > b->y ? a->y : b->y;

    // Account for the initial border from flood-filling.
    x_min += 2;
    x_max += 2;
    y_min += 2;
    y_max += 2;

    if (!is_valid_line(x_min, y_min, x_min, y_max, board))
        return false; // left \/
    if (!is_valid_line(x_max, y_min, x_min, y_max, board))
        return false; // right \/
    if (!is_valid_line(x_min, y_min, x_max, y_min, board))
        return false; // top ->
    if (!is_valid_line(x_min, y_max, x_max, y_max, board))
        return false; // bottom ->

    return true;
}

void draw_line(uint8_t** board, position2_t a, position2_t b, uint8_t color)
{
    if (a.x == b.x) {
        int y_min = a.y > b.y ? b.y : a.y;
        int y_max = a.y > b.y ? a.y : b.y;
        for (int y = y_min; y <= y_max; y++) {
            board[a.x][y] = color;
        }
    } else if (a.y == b.y) {
        int x_min = a.x > b.x ? b.x : a.x;
        int x_max = a.x > b.x ? a.x : b.x;
        for (int x = x_min; x <= x_max; x++) {
            board[x][a.y] = color;
        }
    }
}

typedef struct position_node_t {
    position2_t pos;
    struct position_node_t* next;
} position_node_t;

void flood_fill(uint8_t** board, int board_width, int board_height, int x, int y, uint8_t original_color, uint8_t fill_color)
{
    position_node_t* queue = (position_node_t*)calloc(1, sizeof(*queue));
    queue->pos = (position2_t) { x, y };

    while (queue != NULL) {
        position2_t pos = queue->pos;
        board[pos.x][pos.y] = fill_color;
        for (int i = pos.x - 1; i <= pos.x + 1; i++) {
            for (int j = pos.y - 1; j <= pos.y + 1; j++) {
                if (i < 0 || i >= board_width || j < 0 || j >= board_height)
                    continue;
                if (x == i && y == j)
                    continue;
                uint8_t cur_color = board[i][j];
                if (cur_color == original_color) {
                    board[i][j] = fill_color;
                    // printf("Adding position: %d %d\n", i, j);
                    position_node_t* p = queue;
                    while (p->next != NULL)
                        p = p->next;
                    p->next = (position_node_t*)calloc(1, sizeof(*p));
                    p->next->pos = (position2_t) { i, j };
                }
            }
        }
        queue = queue->next;
    }
}

void draw_rect(uint8_t** board, position2_t a, position2_t b, uint8_t color)
{
    int x_min = a.x > b.x ? b.x : a.x;
    int x_max = a.x > b.x ? a.x : b.x;
    int y_min = a.y > b.y ? b.y : a.y;
    int y_max = a.y > b.y ? a.y : b.y;

    draw_line(board, (position2_t) { .x = x_min, .y = y_min }, (position2_t) { .x = x_min, .y = y_max }, color);
    draw_line(board, (position2_t) { .x = x_min, .y = y_min }, (position2_t) { .x = x_max, .y = y_min }, color);
    draw_line(board, (position2_t) { .x = x_max, .y = y_min }, (position2_t) { .x = x_max, .y = y_max }, color);
    draw_line(board, (position2_t) { .x = x_min, .y = y_max }, (position2_t) { .x = x_max, .y = y_max }, color);
}

uint8_t** build_board(position2_t* positions, int positions_count, int* width_out, int* height_out)
{
    // Calculate the ranges.
    int x_max = 0;
    int y_max = 0;
    for (int i = 0; i < positions_count; i++) {
        position2_t p = positions[i];
        if (p.x > x_max)
            x_max = p.x;
        if (p.y > y_max)
            y_max = p.y;
    }

    // Initialize everything to zero.
    int width = x_max + 1 + 4;
    int height = y_max + 1 + 4;
    uint8_t** board = (uint8_t**)calloc(width, sizeof(*board));
    for (int n = 0; n < width; n++) {
        board[n] = (uint8_t*)calloc(height, sizeof(*board[n]));
    }

    // Draw the borders as full white.
    position2_t p = positions[0];
    p.x += 2;
    p.y += 2;
    for (int i = 1; i < positions_count + 1; i++) {
        position2_t q = positions[i % positions_count];
        q.x += 2;
        q.y += 2;

        draw_line(board, p, q, 255);
        p = q;
    }

    // Flood-fill in the outside area to a lighter gray.
    flood_fill(board, width, height, 0, 0, 0, 200);
    *width_out = width;
    *height_out = height;
    return board;
}

void write_board(uint8_t** board, int width, int height)
{
    FILE* f = fopen("board.pbm", "w");
    fprintf(f, "P2\n");
    fprintf(f, "# Board state for Day 9\n");
    fprintf(f, "%d %d\n", width, height);
    fprintf(f, "255\n");
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            fprintf(f, "%d\n", board[x][y]);
        }
    }

    fclose(f);
}

int compare_ints(const void* a, const void* b)
{
    int* a_i = (int*)a;
    int* b_i = (int*)b;
    return *a_i - *b_i;
}

int atlas_index_for_value(int* atlas, int atlas_count, int value)
{
    for (int i = 0; i < atlas_count; i++)
        if (atlas[i] == value)
            return i;
    printf("Couldn't find an index for value: %d\n", value);
    exit(1);
}

void day9(void)
{
    lines_t lines = read_input(9, false);
    position2_t* positions = (position2_t*)calloc(lines.count, sizeof(*positions));

    for (int i = 0; i < lines.count; i++) {
        char* x_str = strtok(lines.lines[i], ",");
        char* y_str = strtok(NULL, ",");
        positions[i].x = atoi(x_str);
        positions[i].y = atoi(y_str);
    }
    int board_width = -1;
    int board_height = -1;

    // Build an atlas for easier space lookups.
    int* x_atlas = (int*)calloc(lines.count, sizeof(*x_atlas));
    int* y_atlas = (int*)calloc(lines.count, sizeof(*y_atlas));
    for (int i = 0; i < lines.count; i++) {
        x_atlas[i] = positions[i].x;
        y_atlas[i] = positions[i].y;
    }
    qsort(x_atlas, lines.count, sizeof(*x_atlas), compare_ints);
    qsort(y_atlas, lines.count, sizeof(*y_atlas), compare_ints);
    int x_atlas_count = 0;
    int y_atlas_count = 0;
    for (int i = 1; i < lines.count; i++) {
        if (x_atlas[i] != x_atlas[x_atlas_count])
            x_atlas[++x_atlas_count] = x_atlas[i];
        if (y_atlas[i] != y_atlas[y_atlas_count])
            y_atlas[++y_atlas_count] = y_atlas[i];
    }
    x_atlas_count++;
    y_atlas_count++;

    printf("X Atlas:\n");
    for (int i = 0; i < x_atlas_count; i++)
        printf("%3d: %6d\n", i, x_atlas[i]);
    printf("Y Atlas:\n");
    for (int i = 0; i < y_atlas_count; i++)
        printf("%3d: %6d\n", i, y_atlas[i]);

    position2_t* positions_compressed = (position2_t*)calloc(lines.count, sizeof(*positions));
    for (int i = 0; i < lines.count; i++) {
        int x_idx = atlas_index_for_value(x_atlas, x_atlas_count, positions[i].x);
        int y_idx = atlas_index_for_value(y_atlas, y_atlas_count, positions[i].y);
        positions_compressed[i] = (position2_t) { x_idx, y_idx };
    }
    uint8_t** board = build_board(positions_compressed, lines.count, &board_width, &board_height);

    int64_t largest_area = 0;
    int64_t largest_area_constrained = 0;
    position2_t best_const_a;
    position2_t best_const_b;
    for (int i = 0; i < lines.count; i++) {
        for (int j = i + 1; j < lines.count; j++) {
            position2_t actual_pos_i = { x_atlas[positions_compressed[i].x], y_atlas[positions_compressed[i].y] };
            position2_t actual_pos_j = { x_atlas[positions_compressed[j].x], y_atlas[positions_compressed[j].y] };
            int64_t area = (llabs(actual_pos_i.x - actual_pos_j.x) + 1) * (llabs(actual_pos_i.y - actual_pos_j.y) + 1);
            if (area > largest_area)
                largest_area = area;
            if (area > largest_area_constrained && is_valid_rect(&positions_compressed[i], &positions_compressed[j], board)) {
                printf("Found new best area: %lld at %d, %d -> %d, %d\n", area, actual_pos_i.x, actual_pos_i.y, actual_pos_j.x, actual_pos_j.y);
                largest_area_constrained = area;
                best_const_a = positions_compressed[i];
                best_const_b = positions_compressed[j];
            }
        }
    }

    printf("Largest area is (part 1): %lld\n", largest_area);
    best_const_a.x += 2;
    best_const_b.x += 2;
    best_const_a.y += 2;
    best_const_b.y += 2;

    draw_rect(board, best_const_a, best_const_b, 80);
    write_board(board, board_width, board_height);
    printf("Largest red-green area is (part 2): %lld\n", largest_area_constrained);
}

typedef struct {
    char* expected_state;
    char** buttons;
    int* button_energies;
    int buttons_count;
    int index;
} machine_t;

char* make_filled_string(char c, int count)
{
    char* str = (char*)malloc(count * sizeof(str) + 1);
    memset(str, c, count);
    str[count] = '\0';
    return str;
}

void machine_parse(char* line, machine_t* machine)
{
    machine->buttons = NULL;
    machine->button_energies = NULL;
    machine->buttons_count = 0;

    char* whitespace_ptr = NULL;
    for (char* fragment = strtok_r(line, " ", &whitespace_ptr); fragment; fragment = strtok_r(NULL, " ", &whitespace_ptr)) {
        char first = *fragment;
        if (first == '[') {
            machine->expected_state = strdup(fragment + 1);
            machine->expected_state[strlen(machine->expected_state) - 1] = '\0';
        } else if (first == '(') {
            char* button_str = strdup(fragment + 1);
            button_str[strlen(button_str) - 1] = '\0';

            if (machine->buttons == NULL) {
                machine->buttons = (char**)calloc(100, sizeof(*machine->buttons));
            }

            machine->buttons[machine->buttons_count] = make_filled_string('.', strlen(machine->expected_state));
            char* n_state = NULL;
            for (char* n_str = strtok_r(button_str, ",", &n_state); n_str; n_str = strtok_r(NULL, ",", &n_state)) {
                int n = atoi(n_str);
                machine->buttons[machine->buttons_count][n] = '#';
            }
            machine->buttons_count++;
        } else if (first == '{') {
            char* energy_str = strdup(fragment + 1);
            energy_str[strlen(energy_str) - 1] = '\0';
            machine->button_energies = (int*)calloc(strlen(machine->expected_state), sizeof(*machine->button_energies));
            int i = 0;
            char* n_state = NULL;
            for (char* n_str = strtok_r(fragment, ",", &n_state); n_str; n_str = strtok_r(NULL, ",", &n_state)) {
                int n = atoi(n_str);
                machine->button_energies[i] = n;
            }
        } else {
            printf("Unknown first character: %c in string %s\n", first, line);
            exit(1);
        }
    }
}

char* apply_button_pushes(char* state, char* button)
{
    char* new_state = strdup(state);
    for (int i = 0; i < (int)strlen(state); i++) {
        if (button[i] == '#') {
            new_state[i] = new_state[i] == '.' ? '#' : '.';
        }
    }
    return new_state;
}

int* increment_button_pushes(int* button_pushes, int button_pushes_count, int index)
{
    int byte_count = button_pushes_count * sizeof(*button_pushes);
    int* new_button_pushes = (int*)malloc(byte_count);
    memcpy(new_button_pushes, button_pushes, byte_count);
    new_button_pushes[index]++;
    return new_button_pushes;
}

typedef struct {
    char* state;
    int* button_pushes;
    int depth;
    int last_button_push;
} search_record_t;

int sum_pushes(int* button_pushes, int button_pushes_count)
{
    if (button_pushes == NULL) {
        return 99999999;
    }

    int sum = 0;
    for (int i = 0; i < button_pushes_count; i++) {
        sum += button_pushes[i];
    }
    return sum;
}

int* search_states(machine_t* machine)
{
    queue_t q = { 0 };
    search_record_t* initial_record = (search_record_t*)malloc(sizeof(*initial_record));
    *initial_record = (search_record_t) {
        .state = make_filled_string('.', strlen(machine->expected_state)),
        .button_pushes = (int*)calloc(machine->buttons_count, sizeof(int)),
        .depth = 0,
        .last_button_push = -1,
    };
    queue_push(&q, initial_record);
    int* best_button_pushes = NULL;
    int best_button_pushes_sum = 99999999;

    while (true) {
        search_record_t* rec = queue_pop(&q);
        if (rec == NULL) {
            break;
        }
        int current_sum = sum_pushes(rec->button_pushes, machine->buttons_count);
        if (current_sum > best_button_pushes_sum)
            continue;

        if (strcmp(rec->state, machine->expected_state) == 0) {
            if (best_button_pushes_sum > current_sum) {
                int byte_count = machine->buttons_count * sizeof(*rec->button_pushes);
                best_button_pushes = (int*)malloc(byte_count);
                memcpy(best_button_pushes, rec->button_pushes, byte_count);
                best_button_pushes_sum = current_sum;
                continue;
            }
        }

        for (int i = rec->last_button_push + 1; i < machine->buttons_count; i++) {
            char* button = machine->buttons[i];
            printf("[id: %d target: %s current: %s] Investigating button %s (%2d) (current button presses: %d).\n", machine->index, machine->expected_state, rec->state, button, i, current_sum);
            char* new_state = apply_button_pushes(rec->state, button);
            int* new_button_pushes = increment_button_pushes(rec->button_pushes, machine->buttons_count, i);

            search_record_t* new_record = (search_record_t*)malloc(sizeof(*new_record));
            *new_record = (search_record_t) {
                .state = new_state,
                .button_pushes = new_button_pushes,
                .depth = rec->depth + 1,
                .last_button_push = i,
            };
            queue_push(&q, new_record);
        }
        free(rec);
    }
    return best_button_pushes;
}

void day10(void)
{
    lines_t lines = read_input(10, false);
    int total_sum = 0;
    for (int i = 0; i < lines.count; i++) {
        machine_t machine = { 0 };
        printf("Searching solutions for: %s\n", lines.lines[i]);
        machine_parse(lines.lines[i], &machine);
        machine.index = i;
        char* initial_state = make_filled_string('.', strlen(machine.expected_state));
        int* button_pushes = (int*)calloc(machine.buttons_count, sizeof(*button_pushes));
        int* final_button_pushes = search_states(&machine);

        free(initial_state);
        free(button_pushes);

        if (final_button_pushes != NULL) {
            int machine_sum = 0;
            printf("Final buttons:\n");
            for (int i = 0; i < machine.buttons_count; i++) {
                printf("%d ", final_button_pushes[i]);
                machine_sum += final_button_pushes[i];
            }
            total_sum += machine_sum;
            printf("\nTotal Machine Sum for %s is %d\n", lines.lines[i], machine_sum);
        } else {
            printf("ERROR: Did not get a result for machine index: %d\n", i);
        }
    }
    printf("Total sum across all machines (part 1): %d\n", total_sum);
    // Solved via python because Z3 is a pita.
    printf("Total sum across all machines with joltage (part 2): %d\n", 18960);
}

typedef struct server_node_t {
    char* label;
    struct server_node_t** outputs;
    int outputs_count;
} server_node_t;

server_node_t* server_node_by_label(server_node_t* nodes, int* nodes_count, char* label)
{
    for (int i = 0; i < *nodes_count; i++) {
        if (strcmp(nodes[i].label, label) == 0) {
            return &nodes[i];
        }
    }
    server_node_t new_node = {
        .label = label,
        .outputs = (server_node_t**)calloc(30, sizeof(*new_node.outputs)),
        .outputs_count = 0,
    };
    nodes[*nodes_count] = new_node;
    *nodes_count += 1;
    return &nodes[*nodes_count - 1];
}

server_node_t* build_graph(lines_t lines, int* count_out)
{
    // Parse all the nodes and build a graph.
    server_node_t* server_nodes = (server_node_t*)calloc(10000, sizeof(*server_nodes));
    int server_nodes_count = 0;
    for (int i = 0; i < lines.count; i++) {
        server_node_t* current_node = NULL;
        for (char* fragment = strtok(lines.lines[i], " "); fragment; fragment = strtok(NULL, " ")) {
            if (fragment[strlen(fragment) - 1] == ':') {
                char* label = strdup(fragment);
                label[strlen(label) - 1] = '\0';
                current_node = server_node_by_label(server_nodes, &server_nodes_count, label);
            } else {
                server_node_t* child_node = server_node_by_label(server_nodes, &server_nodes_count, strdup(fragment));
                current_node->outputs[current_node->outputs_count++] = child_node;
            }
        }
    }
    *count_out = server_nodes_count;
    return server_nodes;
}

typedef struct {
    char* label;
    int64_t count;
} sum_t;

int64_t count_paths_dfs(server_node_t* node, char* end, sum_t* sums, int* sum_count)
{
    if (sums == NULL) {
        sums = (sum_t*)calloc(1000, sizeof(*sums));
        *sum_count = 0;
    }

    if (strcmp(node->label, end) == 0) {
        return 1;
    }
    for (int i = 0; i < *sum_count; i++) {
        if (strcmp(sums[i].label, node->label) == 0) {
            return sums[i].count;
        }
    }

    int64_t sum = 0;
    for (int i = 0; i < node->outputs_count; i++) {
        server_node_t* child_node = node->outputs[i];
        sum += count_paths_dfs(child_node, end, sums, sum_count);
    }

    bool found = false;
    for (int i = 0; i < *sum_count; i++) {
        if (strcmp(sums[i].label, node->label) == 0) {
            sums[i].count = sum;
            found = true;
        }
    }
    if (!found) {
        sums[*sum_count].label = node->label;
        sums[*sum_count].count = sum;
        *sum_count = (*sum_count) + 1;
    }

    return sum;
}

void day11(void)
{
    lines_t lines = read_input(11, false);
    int server_nodes_count = -1;
    server_node_t* server_nodes = build_graph(lines, &server_nodes_count);
    int sum_count = -1;

    server_node_t* you_node = server_node_by_label(server_nodes, &server_nodes_count, "you");
    int total_paths = count_paths_dfs(you_node, "out", NULL, &sum_count);
    printf("Total count of distinct paths: %d\n", total_paths);

    server_node_t* svr_node = server_node_by_label(server_nodes, &server_nodes_count, "svr");
    char** path = (char**)calloc(1000, sizeof(*path));
    int64_t srv_to_dac = count_paths_dfs(svr_node, "dac", NULL, &sum_count);
    int64_t srv_to_fft = count_paths_dfs(svr_node, "fft", NULL, &sum_count);
    
    server_node_t* dac_node = server_node_by_label(server_nodes, &server_nodes_count, "dac");
    server_node_t* fft_node = server_node_by_label(server_nodes, &server_nodes_count, "fft");
    int64_t dac_to_fft = count_paths_dfs(dac_node, "fft", NULL, &sum_count);
    int64_t fft_to_dac = count_paths_dfs(fft_node, "dac", NULL, &sum_count);
    
    int64_t fft_to_out = count_paths_dfs(fft_node, "out", NULL, &sum_count);
    int64_t dac_to_out = count_paths_dfs(dac_node, "out", NULL, &sum_count);
    
    int64_t total_pt2 = srv_to_dac * dac_to_fft * fft_to_out + srv_to_fft * fft_to_dac * dac_to_out;
    printf("srv->dac: %lld\n", srv_to_dac);
    printf("dac->fft: %lld\n", dac_to_fft);
    printf("fft->out: %lld\n", fft_to_out);
    printf("srv->fft: %lld\n", srv_to_fft);
    printf("fft->dac: %lld\n", fft_to_dac);
    printf("dac->out: %lld\n", dac_to_out);
    
    printf("Paths with dac and fft (part 2): %lld\n", total_pt2);
}

typedef struct {
    char** lines;
    int lines_count;
} shape_t;

typedef struct {
    int width;
    int length;
    int* shape_quantities;
} region_t;

int shape_area(shape_t* shape) {
    int sum = 0;
    for(int i = 0; i < shape->lines_count; i++) {
        for(char* c = shape->lines[i]; *c; c++) {
            if(*c == '#') sum++;
        }
    }
    return sum;
}

void day12(void)
{
    lines_t lines = read_input(12, false);
    
    shape_t* shapes = (shape_t*)calloc(100, sizeof(*shapes));
    int shapes_count = 0;
    region_t* regions = (region_t*)calloc(2000, sizeof(*regions));
    int regions_count = 0;
    
    int shape_idx = -1;
    bool parsing_shape = false;
    for(int i = 0; i < lines.count; i++) {
        char* line = lines.lines[i];
        if(line[0] == '\n' || line[0] == '\0') {
            // It's a newline, skip it.
            if(parsing_shape) {
                parsing_shape = false;
                shapes_count++;
            }
        } 
        else if(line[strlen(line) - 1] == ':') {
            // It's a new shape index
            char* shape_idx_str = strdup(line);
            shape_idx_str[strlen(shape_idx_str) - 1] = '\0';
            shape_idx = atoi(shape_idx_str);
            parsing_shape = true;
        } else if(strchr(line, 'x') != NULL) {
            // It's a region.
            char* x_pos = strchr(line, 'x');
            x_pos[0] = '\0';
            region_t* region = &regions[regions_count];
            region->width = atoi(line);
            char* width_end = NULL;
            region->length = strtol(x_pos + 1, &width_end, 10);
            region->shape_quantities = (int*)calloc(shapes_count, sizeof(*region->shape_quantities));
            int shape_quantity_idx = 0;
            for(char* n_str = strtok(width_end + 1, " "); n_str; n_str = strtok(NULL, " ")) {
                region->shape_quantities[shape_quantity_idx++] = atoi(n_str);
            }
            regions_count++;
        } else {
            // It's part of the shape.
            shape_t* shape = &shapes[shape_idx];
            if(shape->lines == NULL)
                shape->lines = (char**)calloc(3, sizeof(*shape->lines));
            shape->lines[shape->lines_count++] = line;
        }
    }
    
    int fits_as_box = 0;
    int does_not_fit = 0;
    int uncertain = 0;
    for(int ri = 0; ri < regions_count; ri++) {
        region_t* region = &regions[ri];
        int total_shape_area = 0;
        int region_shapes_count = 0;
        for(int si = 0; si < shapes_count; si++) {
            int shape_quantity = region->shape_quantities[si];
            region_shapes_count += shape_quantity;
            total_shape_area += shape_quantity * shape_area(&shapes[si]);
        }
        int total_region_area = region->length * region->width;
        int boxes_count = region->width / 3 * region->length / 3;
        if(region_shapes_count <= boxes_count) {
            fits_as_box++;
        } else if (total_shape_area > total_region_area) {
            does_not_fit++;
        } else {
            uncertain++;
        }
    }
    
    printf("Classified boxes: fit: %d, does not fit: %d, uncertain: %d\n", fits_as_box, does_not_fit, uncertain);
}

int main(void)
{
    printf("Hello world!\n");
    // day1();
    // day2();
    // day3();
    // day4();
    // day5();
    // day6();
    // day7();
    // day8();
    // day9();
    // day10();
    // day11();
    day12();
    return 0;
}
