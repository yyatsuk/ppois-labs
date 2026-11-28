#pragma once


#include <algorithm>
#include <cstddef>
#include <iterator>
#include <list>
#include <ostream>
#include <type_traits>
#include <utility>
#include <vector>

#include "graph_error.hpp"

/// Ориентированный граф, хранящий в вершинах значения типа T.
template <class T>
class DirectedGraph {
    struct Edge;

    /// Вершина: значение и два списка дуг.
    struct Vertex {
        T value;
        std::list<Edge*> out;       ///< исходящие дуги
        std::list<Edge*> incident;  ///< все инцидентные дуги: исходящие и входящие
        explicit Vertex(T v) : value(std::move(v)) {}
    };

    /// Ребро from -> to. В ends лежат ссылки на значения концов: их отдают итераторы рёбер.
    struct Edge {
        Vertex* from;
        Vertex* to;
        std::pair<const T&, const T&> ends;
        Edge(Vertex* f, Vertex* t) : from(f), to(t), ends(f->value, t->value) {}
    };

    /// Что возвращает оператор * итератора: значение вершины.
    struct VertexValue {
        template <class V>
        auto& operator()(V& vertex) const { return vertex.value; }
    };

    /// Что возвращает оператор * итератора: пару концов ребра (элемент общего списка рёбер).
    struct EdgeEnds {
        template <class E>
        const std::pair<const T&, const T&>& operator()(E& edge) const { return edge.ends; }
    };

    /// То же для списка дуг вершины (в нём хранятся указатели на рёбра).
    struct IncidentEnds {
        const std::pair<const T&, const T&>& operator()(const Edge* edge) const { return edge->ends; }
    };

    /// Смежная вершина — конец исходящей дуги.
    struct AdjacentValue {
        T& operator()(Edge* edge) const { return edge->to->value; }
    };

    struct ConstAdjacentValue {
        const T& operator()(const Edge* edge) const { return edge->to->value; }
    };

    /// Двунаправленный итератор-обёртка над итератором std::list.
    /// Get превращает элемент списка в то, что возвращает оператор *.
    template <class Base, class Get>
    class Iter {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using reference = decltype(Get()(*std::declval<Base>()));
        using value_type = std::remove_cv_t<std::remove_reference_t<reference>>;
        using pointer = std::add_pointer_t<reference>;
        using difference_type = std::ptrdiff_t;

        Iter() = default;
        explicit Iter(Base base) : base_(base) {}

        /// Неконстантный итератор неявно превращается в константный (наоборот нельзя).
        template <class OtherBase, class OtherGet,
                  class = std::enable_if_t<
                      std::is_convertible_v<OtherBase, Base> &&
                      std::is_convertible_v<typename Iter<OtherBase, OtherGet>::reference, reference>>>
        Iter(const Iter<OtherBase, OtherGet>& other) : base_(other.base()) {}

        reference operator*() const { return Get()(*base_); }
        pointer operator->() const { return &**this; }

        Iter& operator++() {
            ++base_;
            return *this;
        }
        Iter operator++(int) {
            Iter copy = *this;
            ++base_;
            return copy;
        }
        Iter& operator--() {
            --base_;
            return *this;
        }
        Iter operator--(int) {
            Iter copy = *this;
            --base_;
            return copy;
        }

        Base base() const { return base_; }

        friend bool operator==(const Iter& a, const Iter& b) { return a.base_ == b.base_; }
        friend bool operator!=(const Iter& a, const Iter& b) { return !(a == b); }

    private:
        Base base_{};
    };

public:
    using value_type = T;
    using size_type = std::size_t;
    /// Ребро: пара (значение начала, значение конца).
    using edge_type = std::pair<const T&, const T&>;

    using vertex_iterator = Iter<typename std::list<Vertex>::iterator, VertexValue>;
    using const_vertex_iterator = Iter<typename std::list<Vertex>::const_iterator, VertexValue>;
    using reverse_vertex_iterator = std::reverse_iterator<vertex_iterator>;
    using const_reverse_vertex_iterator = std::reverse_iterator<const_vertex_iterator>;

    using edge_iterator = Iter<typename std::list<Edge>::iterator, EdgeEnds>;
    using const_edge_iterator = Iter<typename std::list<Edge>::const_iterator, EdgeEnds>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;

    using incident_iterator = Iter<typename std::list<Edge*>::iterator, IncidentEnds>;
    using const_incident_iterator = Iter<typename std::list<Edge*>::const_iterator, IncidentEnds>;
    using reverse_incident_iterator = std::reverse_iterator<incident_iterator>;
    using const_reverse_incident_iterator = std::reverse_iterator<const_incident_iterator>;

    using adjacent_iterator = Iter<typename std::list<Edge*>::iterator, AdjacentValue>;
    using const_adjacent_iterator = Iter<typename std::list<Edge*>::const_iterator, ConstAdjacentValue>;
    using reverse_adjacent_iterator = std::reverse_iterator<adjacent_iterator>;
    using const_reverse_adjacent_iterator = std::reverse_iterator<const_adjacent_iterator>;

    /// Создаёт пустой граф.
    DirectedGraph() = default;

    /// Глубокая копия: вершины, рёбра и их порядок.
    DirectedGraph(const DirectedGraph& other) { copy_from(other); }

    /// Присваивание копированием (копия + обмен, поэтому безопасно и при самоприсваивании).
    DirectedGraph& operator=(const DirectedGraph& other) {
        DirectedGraph copy(other);
        vertices_.swap(copy.vertices_);
        edges_.swap(copy.edges_);
        return *this;
    }

    bool empty() const noexcept { return vertices_.empty(); }
    size_type vertex_count() const noexcept { return vertices_.size(); }
    size_type edge_count() const noexcept { return edges_.size(); }

    /// Удаляет все вершины и рёбра.
    void clear() noexcept {
        edges_.clear();
        vertices_.clear();
    }

    bool contains_vertex(const T& value) const { return find_vertex(value) != vertices_end(); }
    bool contains_edge(const T& from, const T& to) const { return find_edge(from, to) != edges_end(); }

    /// Степень вершины: число входящих и исходящих рёбер.
    size_type degree(const T& value) const { return require_vertex(value).incident.size(); }
    size_type in_degree(const T& value) const { return degree(value) - out_degree(value); }
    size_type out_degree(const T& value) const { return require_vertex(value).out.size(); }

    /// Степень ребра from->to: число других рёбер, инцидентных его концам (deg(u) + deg(v) - 2).
    size_type edge_degree(const T& from, const T& to) const {
        require_edge(from, to);
        return degree(from) + degree(to) - 2;
    }

    /// Добавляет вершину в конец списка вершин.
    vertex_iterator add_vertex(T value) {
        if (contains_vertex(value)) {
            throw DuplicateVertexError();
        }
        vertices_.emplace_back(std::move(value));
        return vertex_iterator(std::prev(vertices_.end()));
    }

    /// Добавляет ребро from->to.
    edge_iterator add_edge(const T& from, const T& to) {
        Vertex& a = require_vertex(from);
        Vertex& b = require_vertex(to);
        if (&a == &b) {
            throw LoopEdgeError();
        }
        if (contains_edge(from, to)) {
            throw DuplicateEdgeError();
        }
        edges_.emplace_back(&a, &b);
        Edge* edge = &edges_.back();
        a.out.push_back(edge);
        a.incident.push_back(edge);
        b.incident.push_back(edge);
        return edge_iterator(std::prev(edges_.end()));
    }

    /// Удаляет вершину вместе со всеми инцидентными рёбрами.
    void remove_vertex(const T& value) {
        require_vertex(value);
        erase_vertex(find_vertex(value));
    }

    /// Удаляет ребро from->to.
    void remove_edge(const T& from, const T& to) {
        require_edge(from, to);
        erase_edge(find_edge(from, to));
    }

    /// Удаляет вершину по итератору; возвращает итератор на следующую вершину.
    vertex_iterator erase_vertex(const_vertex_iterator pos) {
        if (pos.base() == vertices_.cend()) {
            throw InvalidIteratorError();
        }
        const Vertex& vertex = *pos.base();
        for (const Edge* edge : std::list<Edge*>(vertex.incident)) {  // копия: erase_edge меняет список
            erase_edge(const_edge_iterator(find_edge_node(edge)));
        }
        return vertex_iterator(vertices_.erase(pos.base()));
    }

    /// Удаляет ребро по итератору; возвращает итератор на следующее ребро.
    edge_iterator erase_edge(const_edge_iterator pos) {
        if (pos.base() == edges_.cend()) {
            throw InvalidIteratorError();
        }
        Edge* edge = const_cast<Edge*>(&*pos.base());  // сам граф не константный, поэтому это безопасно
        edge->from->out.remove(edge);
        edge->from->incident.remove(edge);
        edge->to->incident.remove(edge);
        return edge_iterator(edges_.erase(pos.base()));
    }

    /// Поиск вершины по значению; vertices_end(), если вершины нет.
    vertex_iterator find_vertex(const T& value) { return vertex_iterator(find_in_vertices(vertices_, value)); }
    const_vertex_iterator find_vertex(const T& value) const {
        return const_vertex_iterator(find_in_vertices(vertices_, value));
    }

    /// Поиск ребра from->to; edges_end(), если ребра нет.
    edge_iterator find_edge(const T& from, const T& to) { return edge_iterator(find_in_edges(edges_, from, to)); }
    const_edge_iterator find_edge(const T& from, const T& to) const {
        return const_edge_iterator(find_in_edges(edges_, from, to));
    }

    // ---- итераторы вершин ----
    vertex_iterator vertices_begin() { return vertex_iterator(vertices_.begin()); }
    vertex_iterator vertices_end() { return vertex_iterator(vertices_.end()); }
    const_vertex_iterator vertices_begin() const { return const_vertex_iterator(vertices_.begin()); }
    const_vertex_iterator vertices_end() const { return const_vertex_iterator(vertices_.end()); }
    const_vertex_iterator vertices_cbegin() const { return vertices_begin(); }
    const_vertex_iterator vertices_cend() const { return vertices_end(); }
    reverse_vertex_iterator vertices_rbegin() { return reverse_vertex_iterator(vertices_end()); }
    reverse_vertex_iterator vertices_rend() { return reverse_vertex_iterator(vertices_begin()); }
    const_reverse_vertex_iterator vertices_rbegin() const { return const_reverse_vertex_iterator(vertices_end()); }
    const_reverse_vertex_iterator vertices_rend() const { return const_reverse_vertex_iterator(vertices_begin()); }
    const_reverse_vertex_iterator vertices_crbegin() const { return vertices_rbegin(); }
    const_reverse_vertex_iterator vertices_crend() const { return vertices_rend(); }

    // ---- итераторы рёбер ----
    edge_iterator edges_begin() { return edge_iterator(edges_.begin()); }
    edge_iterator edges_end() { return edge_iterator(edges_.end()); }
    const_edge_iterator edges_begin() const { return const_edge_iterator(edges_.begin()); }
    const_edge_iterator edges_end() const { return const_edge_iterator(edges_.end()); }
    const_edge_iterator edges_cbegin() const { return edges_begin(); }
    const_edge_iterator edges_cend() const { return edges_end(); }
    reverse_edge_iterator edges_rbegin() { return reverse_edge_iterator(edges_end()); }
    reverse_edge_iterator edges_rend() { return reverse_edge_iterator(edges_begin()); }
    const_reverse_edge_iterator edges_rbegin() const { return const_reverse_edge_iterator(edges_end()); }
    const_reverse_edge_iterator edges_rend() const { return const_reverse_edge_iterator(edges_begin()); }
    const_reverse_edge_iterator edges_crbegin() const { return edges_rbegin(); }
    const_reverse_edge_iterator edges_crend() const { return edges_rend(); }

    // ---- итераторы рёбер, инцидентных вершине (VertexNotFoundError, если вершины нет) ----
    incident_iterator incident_begin(const T& v) { return incident_iterator(require_vertex(v).incident.begin()); }
    incident_iterator incident_end(const T& v) { return incident_iterator(require_vertex(v).incident.end()); }
    const_incident_iterator incident_begin(const T& v) const {
        return const_incident_iterator(require_vertex(v).incident.begin());
    }
    const_incident_iterator incident_end(const T& v) const {
        return const_incident_iterator(require_vertex(v).incident.end());
    }
    const_incident_iterator incident_cbegin(const T& v) const { return incident_begin(v); }
    const_incident_iterator incident_cend(const T& v) const { return incident_end(v); }
    reverse_incident_iterator incident_rbegin(const T& v) { return reverse_incident_iterator(incident_end(v)); }
    reverse_incident_iterator incident_rend(const T& v) { return reverse_incident_iterator(incident_begin(v)); }
    const_reverse_incident_iterator incident_rbegin(const T& v) const {
        return const_reverse_incident_iterator(incident_end(v));
    }
    const_reverse_incident_iterator incident_rend(const T& v) const {
        return const_reverse_incident_iterator(incident_begin(v));
    }
    const_reverse_incident_iterator incident_crbegin(const T& v) const { return incident_rbegin(v); }
    const_reverse_incident_iterator incident_crend(const T& v) const { return incident_rend(v); }

    // ---- итераторы смежных вершин (VertexNotFoundError, если вершины нет) ----
    adjacent_iterator adjacent_begin(const T& v) { return adjacent_iterator(require_vertex(v).out.begin()); }
    adjacent_iterator adjacent_end(const T& v) { return adjacent_iterator(require_vertex(v).out.end()); }
    const_adjacent_iterator adjacent_begin(const T& v) const {
        return const_adjacent_iterator(require_vertex(v).out.begin());
    }
    const_adjacent_iterator adjacent_end(const T& v) const {
        return const_adjacent_iterator(require_vertex(v).out.end());
    }
    const_adjacent_iterator adjacent_cbegin(const T& v) const { return adjacent_begin(v); }
    const_adjacent_iterator adjacent_cend(const T& v) const { return adjacent_end(v); }
    reverse_adjacent_iterator adjacent_rbegin(const T& v) { return reverse_adjacent_iterator(adjacent_end(v)); }
    reverse_adjacent_iterator adjacent_rend(const T& v) { return reverse_adjacent_iterator(adjacent_begin(v)); }
    const_reverse_adjacent_iterator adjacent_rbegin(const T& v) const {
        return const_reverse_adjacent_iterator(adjacent_end(v));
    }
    const_reverse_adjacent_iterator adjacent_rend(const T& v) const {
        return const_reverse_adjacent_iterator(adjacent_begin(v));
    }
    const_reverse_adjacent_iterator adjacent_crbegin(const T& v) const { return adjacent_rbegin(v); }
    const_reverse_adjacent_iterator adjacent_crend(const T& v) const { return adjacent_rend(v); }

    // ---- сравнение: сначала по значениям вершин лексикографически, затем по рёбрам ----
    friend bool operator==(const DirectedGraph& a, const DirectedGraph& b) {
        return a.vertex_count() == b.vertex_count() && a.edge_count() == b.edge_count() &&
               std::equal(a.vertices_cbegin(), a.vertices_cend(), b.vertices_cbegin()) &&
               a.sorted_edges() == b.sorted_edges();
    }
    friend bool operator!=(const DirectedGraph& a, const DirectedGraph& b) { return !(a == b); }
    friend bool operator<(const DirectedGraph& a, const DirectedGraph& b) {
        if (std::lexicographical_compare(a.vertices_cbegin(), a.vertices_cend(), b.vertices_cbegin(),
                                         b.vertices_cend())) {
            return true;
        }
        if (std::lexicographical_compare(b.vertices_cbegin(), b.vertices_cend(), a.vertices_cbegin(),
                                         a.vertices_cend())) {
            return false;
        }
        return a.sorted_edges() < b.sorted_edges();
    }
    friend bool operator>(const DirectedGraph& a, const DirectedGraph& b) { return b < a; }
    friend bool operator<=(const DirectedGraph& a, const DirectedGraph& b) { return !(b < a); }
    friend bool operator>=(const DirectedGraph& a, const DirectedGraph& b) { return !(a < b); }

private:
    /// Поиск вершины в списке (для константного и неконстантного списка).
    template <class List>
    static auto find_in_vertices(List& vertices, const T& value) {
        return std::find_if(vertices.begin(), vertices.end(), [&value](const Vertex& v) { return v.value == value; });
    }

    /// Поиск ребра from->to в списке рёбер.
    template <class List>
    static auto find_in_edges(List& edges, const T& from, const T& to) {
        return std::find_if(edges.begin(), edges.end(), [&](const Edge& e) {
            return e.from->value == from && e.to->value == to;
        });
    }

    /// Находит элемент общего списка рёбер по указателю на ребро.
    typename std::list<Edge>::const_iterator find_edge_node(const Edge* edge) const {
        return std::find_if(edges_.cbegin(), edges_.cend(), [edge](const Edge& e) { return &e == edge; });
    }

    const Vertex& require_vertex(const T& value) const {
        const auto it = find_in_vertices(vertices_, value);
        if (it == vertices_.end()) {
            throw VertexNotFoundError();
        }
        return *it;
    }

    Vertex& require_vertex(const T& value) {
        return const_cast<Vertex&>(std::as_const(*this).require_vertex(value));
    }

    void require_edge(const T& from, const T& to) const {
        require_vertex(from);
        require_vertex(to);
        if (find_in_edges(edges_, from, to) == edges_.end()) {
            throw EdgeNotFoundError();
        }
    }

    void copy_from(const DirectedGraph& other) {
        for (const Vertex& vertex : other.vertices_) {
            add_vertex(vertex.value);
        }
        for (const Edge& edge : other.edges_) {
            add_edge(edge.from->value, edge.to->value);
        }
    }

    /// Рёбра как отсортированные пары значений (для сравнения графов).
    std::vector<std::pair<T, T>> sorted_edges() const {
        std::vector<std::pair<T, T>> result;
        for (const Edge& edge : edges_) {
            result.emplace_back(edge.from->value, edge.to->value);
        }
        std::sort(result.begin(), result.end());
        return result;
    }

    std::list<Vertex> vertices_;  ///< список вершин
    std::list<Edge> edges_;       ///< общий список рёбер
};

/// Текстовое представление: {vertices: [a, b]; edges: [a->b]}.
/// Строится по итераторам графа с помощью std::for_each.
template <class T>
std::ostream& operator<<(std::ostream& os, const DirectedGraph<T>& graph) {
    bool first = true;
    os << "{vertices: [";
    std::for_each(graph.vertices_cbegin(), graph.vertices_cend(), [&](const T& vertex) {
        os << (first ? "" : ", ") << vertex;
        first = false;
    });
    first = true;
    os << "]; edges: [";
    std::for_each(graph.edges_cbegin(), graph.edges_cend(), [&](const auto& edge) {
        os << (first ? "" : ", ") << edge.first << "->" << edge.second;
        first = false;
    });
    return os << "]}";
}