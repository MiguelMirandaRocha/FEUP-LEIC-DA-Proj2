#ifndef EDGE_H
#define EDGE_H

template <class T>
class Vertex;

/// @brief Represents an edge in a graph from course materials. Used here as an interference edge between webs.
template <class T>
class Edge {
public:
    /// @brief Constructs an edge.
    /// @param orig Origin vertex.
    /// @param dest Destination vertex.
    /// @param w Edge weight.
    Edge(Vertex<T> *orig, Vertex<T> *dest, double w);

    /// @return The destination vertex.
    Vertex<T> * getDest() const;

    /// @return The edge weight.
    double getWeight() const;

    /// @return True if the edge is marked as selected.
    bool isSelected() const;

    /// @return The origin vertex.
    Vertex<T> * getOrig() const;

    /// @return The reverse edge, or nullptr if not set.
    Edge<T> *getReverse() const;

    /// @return The current flow value.
    double getFlow() const;

    /// @brief Sets the selected flag.
    /// @param selected New value for the selected flag.
    void setSelected(bool selected);

    /// @brief Sets the reverse edge.
    /// @param reverse Pointer to the reverse edge.
    void setReverse(Edge<T> *reverse);

    /// @brief Sets the flow value.
    /// @param flow New flow value.
    void setFlow(double flow);

    /// @brief Sets the edge weight.
    /// @param weight New weight value.
    void setWeight(double weight);

protected:
    Vertex<T> * dest;            ///< Destination vertex.
    double weight;               ///< Edge weight.
    bool selected = false;       ///< Auxiliary flag used by some algorithms.
    Vertex<T> *orig;             ///< Origin vertex.
    Edge<T> *reverse = nullptr;  ///< Reverse edge (residual graph support).
    double flow;                 ///< Current flow.
};

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, double w)
    : orig(orig), dest(dest), weight(w), flow(0) {}

template <class T>
Vertex<T> * Edge<T>::getDest() const { return this->dest; }

template <class T>
double Edge<T>::getWeight() const { return this->weight; }

template <class T>
Vertex<T> * Edge<T>::getOrig() const { return this->orig; }

template <class T>
Edge<T> *Edge<T>::getReverse() const { return this->reverse; }

template <class T>
bool Edge<T>::isSelected() const { return this->selected; }

template <class T>
double Edge<T>::getFlow() const { return flow; }

template <class T>
void Edge<T>::setSelected(bool selected) { this->selected = selected; }

template <class T>
void Edge<T>::setWeight(double weight) { this->weight = weight; }

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) { this->reverse = reverse; }

template <class T>
void Edge<T>::setFlow(double flow) { this->flow = flow; }

#endif
