#include <string>
#include <vector>

void average_values() {
    int values[3] = {12, 18, 24};
    int total = values[0] + values[1] + values[2];
    int average = total / 3;
    (void)average;
}

void digit_sum() {
    int n = 9081;
    int total = 0;
    while (n > 0) {
        total += n % 10;
        n /= 10;
    }
    (void)total;
}

void text_length() {
    std::string text = "cascade";
    std::size_t n = text.size();
    (void)n;
}

void digit_count() {
    int n = 1234567;
    int digits = 0;
    while (n > 0) { digits += 1; n /= 10; }
    (void)digits;
}

void sort_small() {
    int values[4] = {9, 3, 7, 1};
    for (int i = 0; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            if (values[j] < values[i]) {
                int t = values[i];
                values[i] = values[j];
                values[j] = t;
            }
        }
    }
    (void)values[0];
}

void triangular_number() {
    int n = 12;
    int tri = n * (n + 1) / 2;
    (void)tri;
}

void is_even() {
    int n = 256;
    bool even = (n % 2 == 0);
    (void)even;
}

void compute_even_parity_bit() {
    unsigned int byte = 0x9Bu;
    unsigned int folded = byte ^ (byte >> 4);
    folded ^= folded >> 2;
    folded ^= folded >> 1;
    int result = static_cast<int>(folded & 1u);
    (void)result;
}

void reflect_point_across_x_axis() {
    std::vector<int> xs = {3, -2, 0, 5};
    std::vector<int> ys = {4, 7, -1, 0};
    int symmetric_pairs = 0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        int reflected_y = -ys[i];
        for (std::size_t j = 0; j < xs.size(); ++j) {
            if (xs[j] == xs[i] && ys[j] == reflected_y && reflected_y != ys[i]) {
                ++symmetric_pairs;
            }
        }
    }
    int result = symmetric_pairs;
    (void)result;
}

void count_knight_minimum_moves() {
    const int size = 8;
    int target_r = 7, target_c = 7;
    std::vector<int> dist(size * size, -1);
    std::vector<int> queue = {0};
    dist[0] = 0;
    const int dr[8] = {1, 1, -1, -1, 2, 2, -2, -2};
    const int dc[8] = {2, -2, 2, -2, 1, -1, 1, -1};
    for (std::size_t h = 0; h < queue.size(); ++h) {
        int r = queue[h] / size, c = queue[h] % size;
        for (int k = 0; k < 8; ++k) {
            int nr = r + dr[k], nc = c + dc[k];
            if (nr < 0 || nc < 0 || nr >= size || nc >= size || dist[nr * size + nc] >= 0) continue;
            dist[nr * size + nc] = dist[r * size + c] + 1;
            queue.push_back(nr * size + nc);
        }
    }
    int reachable = 0;
    for (int d : dist) if (d >= 0) reachable++;
    int result = dist[target_r * size + target_c] * 100 + reachable;
    (void)result;
}

void multiply_carryless_gf2() {
    unsigned int a = 0b1011u;
    unsigned int b = 0b1101u;
    unsigned int product = 0u;
    for (unsigned int bit = 0; bit < 16u; ++bit) {
        if ((b >> bit) & 1u) {
            product ^= a << bit;
        }
    }
    unsigned int result = product;
    (void)result;
}

void select_bits_by_condition() {
    unsigned int condition = 0xFF00FF00u;
    unsigned int when_true = 0x12345678u;
    unsigned int when_false = 0x9ABCDEF0u;
    unsigned int chosen = (condition & when_true) | (~condition & when_false);
    int picked_true = 0;
    for (unsigned int bit = 0; bit < 32u; ++bit) {
        if (((condition >> bit) & 1u) && (((chosen >> bit) & 1u) == ((when_true >> bit) & 1u))) {
            ++picked_true;
        }
    }
    unsigned int result = chosen;
    (void)picked_true;
    (void)result;
}

void measure_largest_island_area() {
    std::vector<std::string> grid = {"01101", "01001", "00010", "11011", "00001"};
    const int rows = 5, cols = 5;
    std::vector<int> parent(rows * cols), area(rows * cols, 1);
    for (int i = 0; i < rows * cols; ++i) parent[i] = i;
    auto root = [&](int x) { while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; } return x; };
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c) {
            if (grid[r][c] != '1') continue;
            for (int k = 0; k < 2; ++k) {
                int nr = r - (k == 0), nc = c - (k == 1);
                if (nr < 0 || nc < 0 || grid[nr][nc] != '1') continue;
                int a = root(r * cols + c), b = root(nr * cols + nc);
                if (a != b) { parent[b] = a; area[a] += area[b]; }
            }
        }
    int largest = 0;
    for (int i = 0; i < rows * cols; ++i)
        if (grid[i / cols][i % cols] == '1' && root(i) == i && area[i] > largest) largest = area[i];
    int result = largest;
    (void)result;
}

void find_min_subarray_sum() {
    std::vector<int> nums = {3, -4, 2, -3, -1, 7, -5};
    int ending_here = nums[0], minimum = nums[0];
    for (std::size_t i = 1; i < nums.size(); ++i) {
        ending_here = nums[i] < ending_here + nums[i] ? nums[i] : ending_here + nums[i];
        if (ending_here < minimum) minimum = ending_here;
    }
    (void)minimum;
}

void count_components_union_find() {
    const int n = 8;
    std::vector<int> parent(n), rank_of(n, 0);
    for (int i = 0; i < n; ++i) parent[i] = i;
    auto find_root = [&](int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    };
    std::vector<std::pair<int, int>> edges = {{0, 1}, {1, 2}, {3, 4}, {5, 6}, {6, 7}, {2, 0}};
    for (auto [a, b] : edges) {
        int ra = find_root(a), rb = find_root(b);
        if (ra == rb) continue;
        if (rank_of[ra] < rank_of[rb]) std::swap(ra, rb);
        parent[rb] = ra;
        if (rank_of[ra] == rank_of[rb]) rank_of[ra]++;
    }
    int components = 0;
    for (int i = 0; i < n; ++i) if (find_root(i) == i) components++;
    int result = components;
    (void)result;
}

void hash_djb2_string() {
    std::string text = "hello world";
    unsigned int hash = 5381u;
    for (char ch : text) {
        hash = hash * 33u + static_cast<unsigned char>(ch);
    }
    unsigned int result = hash;
    (void)result;
}

void count_bit_transitions() {
    unsigned int sequence = 0b0011100101100011u;
    unsigned int edges = sequence ^ (sequence >> 1);
    int transitions = 0;
    for (int bit = 0; bit < 15; ++bit) {
        transitions += static_cast<int>((edges >> bit) & 1u);
    }
    int result = transitions;
    (void)result;
}

void compute_line_slope_intercept() {
    long long x1 = 1, y1 = 3, x2 = 4, y2 = 12;
    long long rise = y2 - y1;
    long long run = x2 - x1;
    long long slope_milli = run != 0 ? rise * 1000 / run : 0;
    long long intercept_milli = y1 * 1000 - slope_milli * x1;
    long long y_at_ten = slope_milli * 10 + intercept_milli;
    long long result = slope_milli + intercept_milli + y_at_ten;
    (void)result;
}

void compute_longest_plateau() {
    int heights[12] = {1, 2, 2, 2, 3, 3, 1, 1, 1, 1, 0, 5};
    int best = 1, current = 1;
    for (int i = 1; i < 12; ++i) {
        current = heights[i] == heights[i - 1] ? current + 1 : 1;
        best = current > best ? current : best;
    }
    (void)best;
}

void detect_disarium_number() {
    int n = 135;
    std::vector<int> digits;
    for (int t = n; t > 0; t /= 10) digits.push_back(t % 10);
    long long sum = 0;
    for (std::size_t i = 0; i < digits.size(); ++i) {
        int position = static_cast<int>(digits.size() - i);
        long long pw = 1;
        for (int k = 0; k < position; ++k) pw *= digits[i];
        sum += pw;
    }
    bool disarium = sum == n;
    (void)disarium;
}

void test_circle_contains_circle() {
    long long outer[3] = {0, 0, 10};
    long long inners[3][3] = {{1, 1, 3}, {8, 0, 3}, {0, 0, 10}};
    int contained = 0;
    for (int i = 0; i < 3; ++i) {
        long long dx = inners[i][0] - outer[0];
        long long dy = inners[i][1] - outer[1];
        long long gap = outer[2] - inners[i][2];
        if (gap >= 0 && dx * dx + dy * dy <= gap * gap) {
            ++contained;
        }
    }
    int result = contained;
    (void)result;
}

void scan_string_literals_lexer() {
    std::string code = "print(\"hi \\\"there\\\"\") + x \"abc";
    int state = 0;
    int strings_closed = 0;
    int chars_in_strings = 0;
    for (char c : code) {
        if (state == 0) {
            if (c == '"') state = 1;
        } else if (state == 1) {
            if (c == '\\') state = 2;
            else if (c == '"') { state = 0; strings_closed++; }
            else chars_in_strings++;
        } else {
            chars_in_strings++;
            state = 1;
        }
    }
    int result = strings_closed * 100 + chars_in_strings * 10 + state;
    (void)result;
}

void compute_max_row_sum_norm() {
    std::vector<std::vector<int>> m = {{1, -2, 3}, {4, 5, -6}, {-7, 0, 2}};
    int infinity_norm = 0, one_norm = 0;
    for (const auto& row : m) {
        int s = 0;
        for (int v : row) s += v < 0 ? -v : v;
        if (s > infinity_norm) infinity_norm = s;
    }
    for (std::size_t c = 0; c < m[0].size(); ++c) {
        int s = 0;
        for (const auto& row : m) s += row[c] < 0 ? -row[c] : row[c];
        if (s > one_norm) one_norm = s;
    }
    int result = infinity_norm * 100 + one_norm;
    (void)result;
}

void validate_utf8_sequence() {
    std::vector<unsigned int> bytes = {0x48u, 0xC3u, 0xA9u, 0xE2u, 0x82u, 0xACu, 0xFFu};
    bool valid = true;
    std::size_t i = 0;
    while (i < bytes.size() && valid) {
        unsigned int lead = bytes[i];
        std::size_t extra = lead < 0x80u ? 0 : (lead >> 5) == 0x6u ? 1 : (lead >> 4) == 0xEu ? 2 : (lead >> 3) == 0x1Eu ? 3 : 9;
        if (extra == 9 || i + extra >= bytes.size()) { valid = false; break; }
        for (std::size_t k = 1; k <= extra; ++k) {
            if ((bytes[i + k] & 0xC0u) != 0x80u) valid = false;
        }
        i += extra + 1;
    }
    int result = valid ? 1 : 0;
    (void)result;
}

void floyd_cycle_find_duplicate() {
    std::vector<int> nums = {3, 1, 3, 4, 2, 5, 6};
    std::size_t slow = static_cast<std::size_t>(nums[0]);
    std::size_t fast = static_cast<std::size_t>(nums[static_cast<std::size_t>(nums[0])]);
    int guard = 0;
    while (slow != fast && guard < 100) {
        slow = static_cast<std::size_t>(nums[slow]);
        fast = static_cast<std::size_t>(nums[static_cast<std::size_t>(nums[fast])]);
        ++guard;
    }
    slow = 0;
    while (slow != fast && guard < 200) {
        slow = static_cast<std::size_t>(nums[slow]);
        fast = static_cast<std::size_t>(nums[fast]);
        ++guard;
    }
    int duplicate = static_cast<int>(slow);
    (void)duplicate;
    (void)guard;
}

void radix_sort_lsd_base10() {
    std::vector<int> nums = {170, 45, 75, 90, 802, 24, 2, 66};
    int biggest = 0;
    for (int x : nums) if (x > biggest) biggest = x;
    std::vector<int> buffer(nums.size());
    for (int place = 1; biggest / place > 0; place *= 10) {
        int count[10] = {0};
        for (int x : nums) ++count[(x / place) % 10];
        for (int d = 1; d < 10; ++d) count[d] += count[d - 1];
        for (std::size_t i = nums.size(); i > 0; --i) {
            int digit = (nums[i - 1] / place) % 10;
            buffer[static_cast<std::size_t>(--count[digit])] = nums[i - 1];
        }
        nums.swap(buffer);
        if (place > 100000000) break;
    }
    (void)nums.front();
}

extern "C" int subtle_harbor();
extern "C" void frost_orbit();
extern "C" void prime_crescent();

int main() {
    average_values();
    digit_sum();
    text_length();
    digit_count();
    sort_small();
    triangular_number();
    is_even();
    compute_even_parity_bit();
    reflect_point_across_x_axis();
    count_knight_minimum_moves();
    multiply_carryless_gf2();
    select_bits_by_condition();
    measure_largest_island_area();
    find_min_subarray_sum();
    count_components_union_find();
    hash_djb2_string();
    count_bit_transitions();
    compute_line_slope_intercept();
    compute_longest_plateau();
    detect_disarium_number();
    test_circle_contains_circle();
    scan_string_literals_lexer();
    compute_max_row_sum_norm();
    validate_utf8_sequence();
    floyd_cycle_find_duplicate();
    radix_sort_lsd_base10();
    frost_orbit();
    prime_crescent();
    return subtle_harbor();
}
