#include <iostream>
#include <vector>
#include <random>
#include <iomanip>
#include <queue>
#include <string>
#include <limits>
#include <stdexcept>

struct Graph {
    std::vector<std::vector<int>> matrix;
    std::vector<int> ids;
};

struct Parameters {
    int size = 6;
    int start = 0;
    int prob = 50;
    bool weighted = true;
    bool oriented = false;
};

void print_matrix(const Graph& g) {
    if (g.matrix.empty()) return;

    int n = static_cast<int>(g.matrix.size());

    std::cout << std::setw(5) << " ";
    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(5) << g.ids[i];
    }
    std::cout << "\n";

    for (int i = 0; i < n; ++i) {
        std::cout << std::setw(5) << g.ids[i];
        for (int j = 0; j < n; ++j) {
            std::cout << std::setw(5) << g.matrix[i][j];
        }
        std::cout << "\n";
    }
}

void print_dist(const std::vector<int>& dist) {
    std::cout << "DIST:";
    for (int d : dist) {
        std::cout << " " << d;
    }
    std::cout << "\n";
}

int edge_weight(std::mt19937& gen, bool weighted, int prob) {
    std::uniform_int_distribution<int> chance(1, 100);

    if (chance(gen) > prob) return 0;
    if (!weighted) return 1;

    std::uniform_int_distribution<int> weight(1, 9);
    return weight(gen);
}

Graph gen_matrix(std::mt19937& gen, int size, bool weighted,
                 bool oriented, int prob) {
    Graph g;
    g.matrix.assign(size, std::vector<int>(size, 0));
    g.ids.resize(size);

    for (int i = 0; i < size; ++i) {
        g.ids[i] = i;
    }

    if (!oriented) {
        for (int i = 0; i < size; ++i) {
            for (int j = i + 1; j < size; ++j) {
                int edge = edge_weight(gen, weighted, prob);
                g.matrix[i][j] = edge;
                g.matrix[j][i] = edge;
            }
        }
    } else {
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                if (i == j) continue;
                g.matrix[i][j] = edge_weight(gen, weighted, prob);
            }
        }
    }

    return g;
}

std::vector<int> bfs_dist(const Graph& g, int start, bool trace) {
    int n = static_cast<int>(g.matrix.size());
    std::vector<int> DIST(n, -1);
    std::queue<int> Q;

    Q.push(start);
    DIST[start] = 0;

    if (trace) std::cout << "порядок обхода:";

    while (!Q.empty()) {
        int v = Q.front();
        Q.pop();

        if (trace) std::cout << " " << v;

        for (int i = 0; i < n; ++i) {
            if (g.matrix[v][i] > 0 && DIST[i] == -1) {
                Q.push(i);
                DIST[i] = DIST[v] + g.matrix[v][i];
            }
        }
    }

    if (trace) std::cout << "\n";
    return DIST;
}

bool all_reachable(const Graph& g) {
    int n = static_cast<int>(g.matrix.size());

    for (int v = 0; v < n; ++v) {
        std::vector<int> dist = bfs_dist(g, v, false);

        for (int d : dist) {
            if (d < 0) return false;
        }
    }

    return true;
}

Graph make_graph(std::mt19937& gen, const Parameters& p) {
    if (p.size > 1 && p.prob == 0) {
        throw std::runtime_error(
            "при вероятности 0% связный граф с несколькими вершинами невозможен"
        );
    }

    const int max_attempts = 1000;

    for (int attempt = 1; attempt <= max_attempts; ++attempt) {
        Graph g = gen_matrix(gen, p.size, p.weighted, p.oriented, p.prob);

        if (all_reachable(g)) {
            std::cout << "попыток генерации: " << attempt << "\n";
            return g;
        }
    }

    throw std::runtime_error(
        "не удалось создать связный граф за 1000 попыток; "
        "увеличьте вероятность генерации ребра"
    );
}

void print_kind(bool weighted, bool oriented) {
    std::cout << (weighted ? "взвешенный" : "невзвешенный") << ", ";
    std::cout << (oriented ? "ориентированный" : "неориентированный") << "\n";
}

void print_metrics(const Graph& g) {
    int n = static_cast<int>(g.matrix.size());
    std::vector<int> ecc(n);

    std::cout << "расстояния от каждой вершины:\n";

    for (int v = 0; v < n; ++v) {
        std::vector<int> dist = bfs_dist(g, v, false);
        std::cout << "от " << v << ":";

        int mx = dist[0];

        for (int d : dist) {
            std::cout << " " << d;
            if (d > mx) mx = d;
        }

        std::cout << "\n";
        ecc[v] = mx;
    }

    int radius = ecc[0];
    int diameter = ecc[0];

    for (int e : ecc) {
        if (e < radius) radius = e;
        if (e > diameter) diameter = e;
    }

    std::cout << "эксцентриситеты:";
    for (int e : ecc) {
        std::cout << " " << e;
    }

    std::cout << "\nрадиус: " << radius << "\n";
    std::cout << "диаметр: " << diameter << "\n";

    std::cout << "центральные:";
    for (int i = 0; i < n; ++i) {
        if (ecc[i] == radius) std::cout << " " << i;
    }

    std::cout << "\nпериферийные:";
    for (int i = 0; i < n; ++i) {
        if (ecc[i] == diameter) std::cout << " " << i;
    }

    std::cout << "\n";
}

bool parse_int(const std::string& text, int& value) {
    try {
        std::size_t pos = 0;
        int result = std::stoi(text, &pos);

        if (pos != text.size()) return false;

        value = result;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int read_int(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        std::cout << prompt;

        std::string text;
        if (!(std::cin >> text)) {
            throw std::runtime_error("ввод завершён");
        }

        int value;
        if (parse_int(text, value) && value >= minimum && value <= maximum) {
            return value;
        }

        std::cout << "введите целое число от "
                  << minimum << " до " << maximum << "\n";
    }
}

void read_parameters(Parameters& p) {
    p.size = read_int(
        "количество вершин: ",
        1,
        std::numeric_limits<int>::max()
    );

    p.start = read_int(
        "исходная вершина (0.." + std::to_string(p.size - 1) + "): ",
        0,
        p.size - 1
    );

    p.prob = read_int("вероятность генерации ребра (0..100%): ", 0, 100);
    p.weighted = read_int("взвешенный граф (0 - нет, 1 - да): ", 0, 1) == 1;
    p.oriented = read_int("ориентированный граф (0 - нет, 1 - да): ", 0, 1) == 1;
}

void run_search(const Graph& g, int start) {
    std::cout << "исходная вершина: " << start << "\n";
    std::cout << "обход в ширину:\n";

    std::vector<int> dist = bfs_dist(g, start, true);
    print_dist(dist);
}

bool validate_parameters(const Parameters& p) {
    if (p.size < 1) {
        std::cout << "количество вершин должно быть больше 0\n";
        return false;
    }

    if (p.start < 0 || p.start >= p.size) {
        std::cout << "исходная вершина должна быть от 0 до "
                  << p.size - 1 << "\n";
        return false;
    }

    if (p.prob < 0 || p.prob > 100) {
        std::cout << "вероятность должна быть от 0 до 100\n";
        return false;
    }

    return true;
}

bool parse_args(int argc, char* argv[], Parameters& p) {
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];

        if (arg != "-size" && arg != "-start" && arg != "-prob" &&
            arg != "-weighted" && arg != "-oriented") {
            std::cout << "неизвестный аргумент: " << arg << "\n";
            return false;
        }

        if (i + 1 >= argc) {
            std::cout << "укажите значение после " << arg << "\n";
            return false;
        }

        int value;
        if (!parse_int(argv[++i], value)) {
            std::cout << "после " << arg << " требуется целое число\n";
            return false;
        }

        if (arg == "-size") {
            p.size = value;
        } else if (arg == "-start") {
            p.start = value;
        } else if (arg == "-prob") {
            p.prob = value;
        } else {
            if (value != 0 && value != 1) {
                std::cout << "значение " << arg << ": 0 или 1\n";
                return false;
            }

            if (arg == "-weighted") {
                p.weighted = value == 1;
            } else {
                p.oriented = value == 1;
            }
        }
    }

    return validate_parameters(p);
}

int main(int argc, char* argv[]) {
    try {
        Parameters p;

        if (argc == 1) {
            read_parameters(p);
        } else if (!parse_args(argc, argv, p)) {
            return 1;
        }

        std::random_device rd;
        std::mt19937 gen(rd());

        std::cout << "\ntask 1.1:\n";
        print_kind(p.weighted, p.oriented);
        std::cout << "вершин: " << p.size << "\n";
        std::cout << "вероятность ребра: " << p.prob << "%\n";

        Graph g = make_graph(gen, p);

        std::cout << "матрица смежности:\n";
        print_matrix(g);

        std::cout << "\ntask 1.2:\n";
        run_search(g, p.start);

        std::cout << "\ntask 2:\n";
        print_metrics(g);
    } catch (const std::exception& e) {
        std::cerr << "ошибка: " << e.what() << "\n";
        return 1;
    }

    return 0;
}