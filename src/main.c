#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int circuit_compare(const void* a, const void* b) {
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
    for(int i = 0; i < 3; i++) {
        total *= circuits[i].position_count;
    }
    printf("Three largest circuit multiplied (part 1): %d\n", total);
    
    while(true) {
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
        for(int i = 0; i < lines.count; i++)
            if(circuits[i].position_count > 0)
                active_circuit_count++;
        printf("Active circuit count: %d\n", active_circuit_count);
        if(active_circuit_count == 1)
            break;
    }
    
    connection_t last_conn = connections[connections_count - 1];
    uint64_t mult = positions[last_conn.a_index].x * positions[last_conn.b_index].x;
    printf("Last connection made was: %d to %d\n", last_conn.a_index, last_conn.b_index);
    printf("Last two junction boxes multiplied (part 2): %llu\n", mult);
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
    day8();
    return 0;
}
