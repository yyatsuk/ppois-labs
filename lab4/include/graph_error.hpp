#pragma once

#include <stdexcept>

/// Базовое исключение графа.
class GraphError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

/// Вершина с указанным значением отсутствует в графе.
class VertexNotFoundError : public GraphError {
public:
    VertexNotFoundError() : GraphError("Vertex not found") {}
};

/// Вершина с таким значением уже есть в графе.
class DuplicateVertexError : public GraphError {
public:
    DuplicateVertexError() : GraphError("Vertex already exists") {}
};

/// Ребро между указанными вершинами отсутствует.
class EdgeNotFoundError : public GraphError {
public:
    EdgeNotFoundError() : GraphError("Edge not found") {}
};

/// Ребро между указанными вершинами уже есть (кратные рёбра запрещены).
class DuplicateEdgeError : public GraphError {
public:
    DuplicateEdgeError() : GraphError("Edge already exists") {}
};

/// Петли (ребро из вершины в саму себя) запрещены.
class LoopEdgeError : public GraphError {
public:
    LoopEdgeError() : GraphError("Loops are not allowed") {}
};

/// Итератор указывает на end() и не может быть разыменован или удалён.
class InvalidIteratorError : public GraphError {
public:
    InvalidIteratorError() : GraphError("Iterator does not point to an element") {}
};