#ifndef RBFNETWORK_RBF_UNIT_H
#define RBFNETWORK_RBF_UNIT_H


#include <vector>
#include <list>
#include <map>
#include <memory>
#include <string>
#include "nlohmann/json.hpp"

// Represents a single RBF unit (a node in the graph)
// Bernd Fritzke algorithm: fast learning with RBF networks

struct RBFNode {
    std::vector<double> center; // Position in the input space
    double accumulated_error = 0.0;

    // Edges to neighbors. The key is a pointer to the neighbor node,
    // and the value is the "age" of the connection.
    // Using pointers is efficient and stable with std::list.
    std::map<RBFNode*, int> neighbors;

    // Constructor to initialize the center vector
    explicit RBFNode(const std::vector<double>& input) : center(input) {}

};

// Main class for the Growing Neural Gas network
class GrowingNeuralGas {
public:
    // Method to process a new input vector
    void train(const std::vector<double>& input);

    // A public getter to allow tests to inspect the number of nodes.
    [[nodiscard]] std::size_t getNodeCount() const {
        return nodes.size();
    }

    // Export the network state to a JSON file
    void export_to_json(const std::string& filename) const;


private:
    // Using std::list because pointers to nodes remain valid
    // even when other nodes are added or removed.
    std::list<RBFNode> nodes;
    unsigned long training_iterations = 0;

    // Algorithm parameters
    double learning_rate_bmu = 0.2;
    double learning_rate_neighbor = 0.006;
    int max_edge_age = 88;
    int add_node_interval = 100;
    double alpha = 0.5; // Error reduction factor for new node's neighbors
    double error_decay_rate = 0.0005;
    // ... other parameters
};

#endif //RBFNETWORK_RBF_UNIT_H
