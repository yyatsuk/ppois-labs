#include <catch2/catch_test_macros.hpp>
#include <algorithm>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
#include "directed_graph.hpp"

using Graph = DirectedGraph<std::string>;
using Strings = std::vector<std::string>;

namespace {

/// Граф: вершины a, b, c, d, e; рёбра a->b, a->c, b->c, c->a, c->d. Вершина e изолирована.
Graph makeSample() {
    Graph graph;
    for (const char* name : {"a", "b", "c", "d", "e"}) {
        graph.add_vertex(name);
    }
    graph.add_edge("a", "b");
    graph.add_edge("a", "c");
    graph.add_edge("b", "c");
    graph.add_edge("c", "a");
    graph.add_edge("c", "d");
    return graph;
}

/// Собирает элементы диапазона итераторов в вектор строк (рёбра выводятся как "a->b").
template <typename It>
Strings collect(It first, It last) {
    Strings result;
    for (; first != last; ++first) {
        if constexpr (std::is_convertible_v<decltype(*first), std::string>) {
            result.push_back(*first);
        } else {
            result.push_back(first->first + "->" + first->second);
        }
    }
    return result;
}

std::string toText(const Graph& graph) {
    std::ostringstream stream;
    stream << graph;
    return stream.str();
}

/// Значение, копирование которого можно заставить завершиться исключением.
struct Fragile {
    static inline int copiesLeft = 0;
    int id;
    explicit Fragile(int value) : id(value) {}
    Fragile(const Fragile& other) : id(other.id) {
        if (copiesLeft-- == 0) {
            throw std::runtime_error("copy failed");
        }
    }
    bool operator==(const Fragile& other) const { return id == other.id; }
};

}  // namespace

// ============ Graph: вершины и рёбра (6 тестов) ============

TEST_CASE("Graph: empty by default", "[graph]") {
    Graph graph;
    REQUIRE(graph.empty());
    REQUIRE(graph.vertex_count() == 0);
    REQUIRE(graph.edge_count() == 0);
    REQUIRE(toText(graph) == "{vertices: []; edges: []}");
}

TEST_CASE("Graph: add vertex", "[graph]") {
    Graph graph;
    auto it = graph.add_vertex("a");
    REQUIRE(*it == "a");
    REQUIRE(graph.contains_vertex("a"));
    REQUIRE_FALSE(graph.contains_vertex("b"));
    REQUIRE(graph.vertex_count() == 1);
    REQUIRE_FALSE(graph.empty());
}

TEST_CASE("Graph: cannot add duplicate vertex", "[graph]") {
    Graph graph;
    graph.add_vertex("a");
    REQUIRE_THROWS_AS(graph.add_vertex("a"), DuplicateVertexError);
    REQUIRE(graph.vertex_count() == 1);
}

TEST_CASE("Graph: add edge is directed", "[graph]") {
    Graph graph = makeSample();
    REQUIRE(graph.edge_count() == 5);
    REQUIRE(graph.contains_edge("a", "b"));
    REQUIRE_FALSE(graph.contains_edge("b", "a"));
    REQUIRE_FALSE(graph.contains_edge("a", "x"));
    REQUIRE_FALSE(graph.contains_edge("x", "a"));
}

TEST_CASE("Graph: add edge errors", "[graph]") {
    Graph graph = makeSample();
    REQUIRE_THROWS_AS(graph.add_edge("x", "a"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.add_edge("a", "x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.add_edge("a", "a"), LoopEdgeError);
    REQUIRE_THROWS_AS(graph.add_edge("a", "b"), DuplicateEdgeError);
    REQUIRE(graph.edge_count() == 5);
    graph.add_edge("b", "a");  // обратное ребро - другое ребро
    REQUIRE(graph.edge_count() == 6);
}

TEST_CASE("Graph: clear removes everything", "[graph]") {
    Graph graph = makeSample();
    graph.clear();
    REQUIRE(graph.empty());
    REQUIRE(graph.edge_count() == 0);
    graph.add_vertex("again");
    REQUIRE(graph.vertex_count() == 1);
}

// ============ Graph: степени (3 теста) ============

TEST_CASE("Graph: vertex degree", "[graph][degree]") {
    Graph graph = makeSample();
    REQUIRE(graph.degree("a") == 3);
    REQUIRE(graph.degree("c") == 4);
    REQUIRE(graph.degree("d") == 1);
    REQUIRE(graph.degree("e") == 0);
    REQUIRE(graph.in_degree("c") == 2);
    REQUIRE(graph.out_degree("c") == 2);
}

TEST_CASE("Graph: edge degree", "[graph][degree]") {
    Graph graph = makeSample();
    REQUIRE(graph.edge_degree("a", "b") == 3);  // deg(a) + deg(b) - 2 = 3 + 2 - 2
    REQUIRE(graph.edge_degree("c", "d") == 3);
}

TEST_CASE("Graph: degree errors", "[graph][degree]") {
    Graph graph = makeSample();
    REQUIRE_THROWS_AS(graph.degree("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.in_degree("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.out_degree("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.edge_degree("b", "a"), EdgeNotFoundError);
    REQUIRE_THROWS_AS(graph.edge_degree("x", "a"), VertexNotFoundError);
}

// ============ Graph: удаление и поиск (6 тестов) ============

TEST_CASE("Graph: remove edge", "[graph][remove]") {
    Graph graph = makeSample();
    graph.remove_edge("a", "b");
    REQUIRE_FALSE(graph.contains_edge("a", "b"));
    REQUIRE(graph.edge_count() == 4);
    REQUIRE(graph.degree("a") == 2);
    REQUIRE_THROWS_AS(graph.remove_edge("a", "b"), EdgeNotFoundError);
    REQUIRE_THROWS_AS(graph.remove_edge("a", "x"), VertexNotFoundError);
}

TEST_CASE("Graph: remove vertex removes its edges", "[graph][remove]") {
    Graph graph = makeSample();
    graph.remove_vertex("c");
    REQUIRE_FALSE(graph.contains_vertex("c"));
    REQUIRE(graph.vertex_count() == 4);
    REQUIRE(graph.edge_count() == 1);
    REQUIRE(toText(graph) == "{vertices: [a, b, d, e]; edges: [a->b]}");
    REQUIRE_THROWS_AS(graph.remove_vertex("c"), VertexNotFoundError);
}

TEST_CASE("Graph: erase vertex by iterator", "[graph][remove]") {
    Graph graph = makeSample();
    auto next = graph.erase_vertex(graph.find_vertex("b"));
    REQUIRE(*next == "c");
    REQUIRE(graph.edge_count() == 3);

    next = graph.erase_vertex(graph.find_vertex("e"));
    REQUIRE(next == graph.vertices_end());
    REQUIRE_THROWS_AS(graph.erase_vertex(graph.vertices_end()), InvalidIteratorError);
}

TEST_CASE("Graph: erase edge by iterator", "[graph][remove]") {
    Graph graph = makeSample();
    auto next = graph.erase_edge(graph.find_edge("a", "b"));
    REQUIRE(next->first == "a");
    REQUIRE(next->second == "c");
    REQUIRE(graph.edge_count() == 4);

    next = graph.erase_edge(graph.find_edge("c", "d"));
    REQUIRE(next == graph.edges_end());
    REQUIRE_THROWS_AS(graph.erase_edge(graph.edges_end()), InvalidIteratorError);
}

TEST_CASE("Graph: find vertex and find edge", "[graph][remove]") {
    Graph graph = makeSample();
    REQUIRE(*graph.find_vertex("c") == "c");
    REQUIRE(graph.find_vertex("x") == graph.vertices_end());
    REQUIRE(graph.find_edge("a", "b") != graph.edges_end());
    REQUIRE(graph.find_edge("b", "a") == graph.edges_end());
    REQUIRE(graph.find_edge("x", "a") == graph.edges_end());

    const Graph& view = graph;
    REQUIRE(*view.find_vertex("d") == "d");
    REQUIRE(view.find_vertex("x") == view.vertices_end());
    REQUIRE(view.find_edge("c", "d") != view.edges_end());
    REQUIRE(view.find_edge("d", "c") == view.edges_end());
}

TEST_CASE("Graph: erase everything through iterators", "[graph][remove]") {
    Graph graph = makeSample();
    while (graph.edges_begin() != graph.edges_end()) {
        graph.erase_edge(graph.edges_begin());
    }
    REQUIRE(graph.edge_count() == 0);
    while (!graph.empty()) {
        graph.erase_vertex(graph.vertices_begin());
    }
    REQUIRE(graph.empty());
}

// ============ Graph: копирование, сравнение, вывод (6 тестов) ============

TEST_CASE("Graph: copy constructor makes a deep copy", "[graph][copy]") {
    Graph original = makeSample();
    Graph copy(original);
    REQUIRE(copy == original);

    copy.remove_vertex("a");
    copy.add_vertex("z");
    REQUIRE(original.vertex_count() == 5);
    REQUIRE(original.contains_edge("a", "b"));
    REQUIRE(copy != original);
}

TEST_CASE("Graph: copy assignment", "[graph][copy]") {
    Graph source = makeSample();
    Graph target;
    target.add_vertex("old");
    target = source;
    REQUIRE(target == source);

    target.remove_edge("a", "b");
    REQUIRE(source.contains_edge("a", "b"));

    Graph& alias = source;
    source = alias;  // присваивание самому себе
    REQUIRE(source.edge_count() == 5);
}

TEST_CASE("Graph: copy failure throws and does not leak", "[graph][copy]") {
    Fragile::copiesLeft = 1000;
    DirectedGraph<Fragile> graph;
    graph.add_vertex(Fragile(1));
    graph.add_vertex(Fragile(2));
    graph.add_edge(Fragile(1), Fragile(2));

    Fragile::copiesLeft = 1;
    REQUIRE_THROWS_AS(DirectedGraph<Fragile>(graph), std::runtime_error);
    Fragile::copiesLeft = 1000;
    DirectedGraph<Fragile> copy(graph);
    REQUIRE(copy.contains_edge(Fragile(1), Fragile(2)));
}

TEST_CASE("Graph: equality", "[graph][compare]") {
    Graph a = makeSample();
    Graph b = makeSample();
    REQUIRE(a == b);
    REQUIRE_FALSE(a != b);

    b.remove_edge("c", "d");
    REQUIRE(a != b);

    Graph reordered;
    for (const char* name : {"b", "a", "c", "d", "e"}) {
        reordered.add_vertex(name);
    }
    REQUIRE(a != reordered);
}

TEST_CASE("Graph: ordering operators", "[graph][compare]") {
    Graph small;
    small.add_vertex("a");
    Graph large;
    large.add_vertex("a");
    large.add_vertex("b");
    REQUIRE(small < large);
    REQUIRE(large > small);
    REQUIRE(small <= large);
    REQUIRE(large >= small);
    REQUIRE(small <= small);
    REQUIRE_FALSE(large < small);

    Graph other;
    other.add_vertex("b");
    REQUIRE(small < other);  // сравнение по значениям вершин

    Graph withEdge = makeSample();
    Graph withoutEdge = makeSample();
    withoutEdge.remove_edge("c", "d");
    REQUIRE(withoutEdge < withEdge);  // вершины равны - сравнение по рёбрам
    REQUIRE(withEdge > withoutEdge);
    REQUIRE_FALSE(withEdge < withEdge);
}

TEST_CASE("Graph: text output", "[graph][compare]") {
    REQUIRE(toText(makeSample()) == "{vertices: [a, b, c, d, e]; edges: [a->b, a->c, b->c, c->a, c->d]}");

    DirectedGraph<int> numbers;
    numbers.add_vertex(1);
    numbers.add_vertex(2);
    numbers.add_edge(1, 2);
    std::ostringstream stream;
    stream << numbers;
    REQUIRE(stream.str() == "{vertices: [1, 2]; edges: [1->2]}");
}

// ============ Graph: итераторы вершин и рёбер (5 тестов) ============

TEST_CASE("Graph iterators: vertices forward and reverse", "[graph][iterator]") {
    Graph graph = makeSample();
    const Strings forward = {"a", "b", "c", "d", "e"};
    const Strings backward = {"e", "d", "c", "b", "a"};
    REQUIRE(collect(graph.vertices_begin(), graph.vertices_end()) == forward);
    REQUIRE(collect(graph.vertices_rbegin(), graph.vertices_rend()) == backward);

    const Graph& view = graph;
    REQUIRE(collect(view.vertices_cbegin(), view.vertices_cend()) == forward);
    REQUIRE(collect(view.vertices_crbegin(), view.vertices_crend()) == backward);
    REQUIRE(collect(view.vertices_begin(), view.vertices_end()) == forward);
    REQUIRE(collect(view.vertices_rbegin(), view.vertices_rend()) == backward);
}

TEST_CASE("Graph iterators: edges forward and reverse", "[graph][iterator]") {
    Graph graph = makeSample();
    const Strings forward = {"a->b", "a->c", "b->c", "c->a", "c->d"};
    const Strings backward(forward.rbegin(), forward.rend());
    REQUIRE(collect(graph.edges_begin(), graph.edges_end()) == forward);
    REQUIRE(collect(graph.edges_rbegin(), graph.edges_rend()) == backward);

    const Graph& view = graph;
    REQUIRE(collect(view.edges_cbegin(), view.edges_cend()) == forward);
    REQUIRE(collect(view.edges_crbegin(), view.edges_crend()) == backward);
    REQUIRE(collect(view.edges_begin(), view.edges_end()) == forward);
    REQUIRE(collect(view.edges_rbegin(), view.edges_rend()) == backward);
}

TEST_CASE("Graph iterators: bidirectional operations", "[graph][iterator]") {
    Graph graph = makeSample();
    auto it = graph.vertices_begin();
    REQUIRE(it->size() == 1);
    REQUIRE(*it++ == "a");
    REQUIRE(*it == "b");
    REQUIRE(*it-- == "b");
    REQUIRE(it == graph.vertices_begin());

    auto last = graph.vertices_end();
    --last;
    REQUIRE(*last == "e");
    REQUIRE(std::distance(graph.vertices_begin(), graph.vertices_end()) == 5);
}

TEST_CASE("Graph iterators: edge iterator operations", "[graph][iterator]") {
    Graph graph = makeSample();
    auto it = graph.edges_begin();
    REQUIRE(it->first == "a");
    REQUIRE((*it++).second == "b");
    REQUIRE((*it--).second == "c");
    REQUIRE(it == graph.edges_begin());

    auto last = graph.edges_end();
    --last;
    REQUIRE(last->second == "d");
}

TEST_CASE("Graph iterators: modify through iterator and convert to const", "[graph][iterator]") {
    Graph graph = makeSample();
    *graph.vertices_begin() = "renamed";
    REQUIRE(graph.contains_vertex("renamed"));

    Graph::const_vertex_iterator constVertex = graph.vertices_begin();
    REQUIRE(*constVertex == "renamed");
    Graph::const_edge_iterator constEdge = graph.edges_begin();
    REQUIRE(constEdge == graph.edges_cbegin());
    Graph::const_incident_iterator constIncident = graph.incident_begin("c");
    REQUIRE(constIncident == graph.incident_cbegin("c"));
    Graph::const_adjacent_iterator constAdjacent = graph.adjacent_begin("c");
    REQUIRE(constAdjacent == graph.adjacent_cbegin("c"));
}

// ============ Graph: инцидентные рёбра и смежные вершины (6 тестов) ============

TEST_CASE("Graph incident: edges in order of addition", "[graph][incident]") {
    Graph graph = makeSample();
    const Strings forward = {"a->c", "b->c", "c->a", "c->d"};
    const Strings backward(forward.rbegin(), forward.rend());
    REQUIRE(collect(graph.incident_begin("c"), graph.incident_end("c")) == forward);
    REQUIRE(collect(graph.incident_rbegin("c"), graph.incident_rend("c")) == backward);

    const Graph& view = graph;
    REQUIRE(collect(view.incident_cbegin("c"), view.incident_cend("c")) == forward);
    REQUIRE(collect(view.incident_crbegin("c"), view.incident_crend("c")) == backward);
    REQUIRE(collect(view.incident_begin("c"), view.incident_end("c")) == forward);
    REQUIRE(collect(view.incident_rbegin("c"), view.incident_rend("c")) == backward);
}

TEST_CASE("Graph incident: only incoming, isolated and only outgoing", "[graph][incident]") {
    Graph graph = makeSample();
    REQUIRE(collect(graph.incident_begin("d"), graph.incident_end("d")) == Strings{"c->d"});
    REQUIRE(collect(graph.incident_rbegin("d"), graph.incident_rend("d")) == Strings{"c->d"});
    REQUIRE(graph.incident_begin("e") == graph.incident_end("e"));
    REQUIRE(graph.incident_rbegin("e") == graph.incident_rend("e"));

    graph.add_vertex("f");
    graph.add_edge("f", "a");
    REQUIRE(collect(graph.incident_begin("f"), graph.incident_end("f")) == Strings{"f->a"});
    REQUIRE(collect(graph.incident_rbegin("f"), graph.incident_rend("f")) == Strings{"f->a"});
}

TEST_CASE("Graph incident: iterator operations", "[graph][incident]") {
    Graph graph = makeSample();
    auto it = graph.incident_begin("c");
    REQUIRE(it->first == "a");  // a->c
    ++it;
    ++it;
    REQUIRE(it->first == "c");  // c->a
    --it;
    REQUIRE(it->first == "b");  // b->c
    REQUIRE((*it++).first == "b");
    REQUIRE((*it--).second == "a");

    auto end = graph.incident_end("c");
    --end;
    REQUIRE(end->second == "d");
    REQUIRE(std::distance(graph.incident_begin("c"), graph.incident_end("c")) == 4);
}

TEST_CASE("Graph adjacent: vertices reached by outgoing edges", "[graph][adjacent]") {
    Graph graph = makeSample();
    REQUIRE(collect(graph.adjacent_begin("c"), graph.adjacent_end("c")) == Strings{"a", "d"});
    REQUIRE(collect(graph.adjacent_rbegin("c"), graph.adjacent_rend("c")) == Strings{"d", "a"});
    REQUIRE(graph.adjacent_begin("d") == graph.adjacent_end("d"));

    const Graph& view = graph;
    REQUIRE(collect(view.adjacent_cbegin("a"), view.adjacent_cend("a")) == Strings{"b", "c"});
    REQUIRE(collect(view.adjacent_crbegin("a"), view.adjacent_crend("a")) == Strings{"c", "b"});
    REQUIRE(collect(view.adjacent_begin("a"), view.adjacent_end("a")) == Strings{"b", "c"});
    REQUIRE(collect(view.adjacent_rbegin("a"), view.adjacent_rend("a")) == Strings{"c", "b"});
}

TEST_CASE("Graph adjacent: iterator operations", "[graph][adjacent]") {
    Graph graph = makeSample();
    auto it = graph.adjacent_begin("a");
    REQUIRE(*it++ == "b");
    REQUIRE(*it-- == "c");
    REQUIRE(it == graph.adjacent_begin("a"));
    REQUIRE(std::distance(graph.adjacent_begin("a"), graph.adjacent_end("a")) == 2);
}

TEST_CASE("Graph incident and adjacent: missing vertex throws", "[graph][incident]") {
    Graph graph = makeSample();
    const Graph& view = graph;
    REQUIRE_THROWS_AS(graph.incident_begin("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(view.incident_end("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(graph.adjacent_begin("x"), VertexNotFoundError);
    REQUIRE_THROWS_AS(view.adjacent_end("x"), VertexNotFoundError);
}