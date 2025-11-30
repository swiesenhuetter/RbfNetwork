#include "rbf_unit.h"
#include <vector>
#include <cmath>
#include <limits>
#include <iterator>
#include <algorithm>
#include <fstream>
#include "nlohmann/json.hpp"

using json = nlohmann::json;

// Helper function to calculate Euclidean distance
double euclidean_distance(const std::vector<double>& a, const std::vector<double>& b) {
    double distance = 0.0;
    for (size_t i = 0; i < a.size(); ++i) {
        distance += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return std::sqrt(distance);
}

void GrowingNeuralGas::train(const std::vector<double>& input) {
    if (nodes.size() < 2) {
        nodes.emplace_back(input);
        return;
    }

    training_iterations++;

    // Step 1: Find the best and second best matching units
    RBFNode* bmu1 = nullptr;
    RBFNode* bmu2 = nullptr;
    double min_dist1 = std::numeric_limits<double>::max();
    double min_dist2 = std::numeric_limits<double>::max();

    for (auto& node : nodes) {
        double dist = euclidean_distance(input, node.center);
        if (dist < min_dist1) {
            min_dist2 = min_dist1;
            bmu2 = bmu1;
            min_dist1 = dist;
            bmu1 = &node;
        } else if (dist < min_dist2) {
            min_dist2 = dist;
            bmu2 = &node;
        }
    }

    // Step 2: Update accumulated error
    if(bmu1) {
        bmu1->accumulated_error += min_dist1;
    }

    // Step 3: Create/refresh edge between best units
    if (bmu1 && bmu2) {
        bmu1->neighbors[bmu2] = 0; // Reset age
        bmu2->neighbors[bmu1] = 0; // Reset age
    }

    // Step 4: Adapt the position of the BMU and its neighbors
    if (bmu1) {
        // Move BMU
        for (size_t i = 0; i < input.size(); ++i) {
            bmu1->center[i] += learning_rate_bmu * (input[i] - bmu1->center[i]);
        }

        // Move neighbors and increment their edge ages
        for (auto const& [neighbor, age] : bmu1->neighbors) {
            for (size_t i = 0; i < input.size(); ++i) {
                neighbor->center[i] += learning_rate_neighbor * (input[i] - neighbor->center[i]);
            }
        }
    }
    
    // Step 5: Increment the age of all edges connected to the BMU
    if (bmu1) {
        for (auto& [neighbor, age] : bmu1->neighbors) {
            age++;
        }
    }

    // Step 6: Add a new node periodically
    if (training_iterations % add_node_interval == 0 && nodes.size() < 100 /*max_nodes*/) {
        // Find node with max error
        auto max_error_node_it = std::max_element(nodes.begin(), nodes.end(), 
            [](const RBFNode& a, const RBFNode& b){
                return a.accumulated_error < b.accumulated_error;
            });

        if(max_error_node_it != nodes.end() && !max_error_node_it->neighbors.empty()){
            RBFNode* max_error_node = &*max_error_node_it;

            // Find neighbor of max_error_node with max error
            RBFNode* neighbor_with_max_error = nullptr;
            double max_neighbor_error = -1.0;

            for(auto const& [neighbor, age] : max_error_node->neighbors){
                if(neighbor->accumulated_error > max_neighbor_error){
                    max_neighbor_error = neighbor->accumulated_error;
                    neighbor_with_max_error = neighbor;
                }
            }

            if(neighbor_with_max_error){
                // Create new node halfway between them
                std::vector<double> new_center(max_error_node->center.size());
                for(size_t i=0; i<new_center.size(); ++i){
                    new_center[i] = 0.5 * (max_error_node->center[i] + neighbor_with_max_error->center[i]);
                }
                nodes.emplace_back(new_center);
                RBFNode* new_node = &nodes.back();

                // Update errors and edges
                max_error_node->accumulated_error *= alpha;
                neighbor_with_max_error->accumulated_error *= alpha;
                new_node->accumulated_error = max_error_node->accumulated_error;

                max_error_node->neighbors.erase(neighbor_with_max_error);
                neighbor_with_max_error->neighbors.erase(max_error_node);

                new_node->neighbors[max_error_node] = 0;
                max_error_node->neighbors[new_node] = 0;
                new_node->neighbors[neighbor_with_max_error] = 0;
                neighbor_with_max_error->neighbors[new_node] = 0;
            }
        }
    }

    // Step 7: Prune old edges and isolated nodes
    for (auto it = nodes.begin(); it != nodes.end(); ) {
        auto& node = *it;
        for (auto jt = node.neighbors.begin(); jt != node.neighbors.end(); ) {
            if (jt->second > max_edge_age) {
                RBFNode* neighbor = jt->first;
                neighbor->neighbors.erase(&*it);
                jt = node.neighbors.erase(jt);
            } else {
                ++jt;
            }
        }
        if (node.neighbors.empty()) {
            it = nodes.erase(it);
        } else {
            ++it;
        }
    }

    // Step 8: Decay all errors
    for(auto& node : nodes){
        node.accumulated_error *= (1.0 - error_decay_rate);
    }
}

void GrowingNeuralGas::export_to_json(const std::string& filename) const {
    json j;
    j["nodes"] = json::array();
    j["edges"] = json::array();

    // Create a map from node pointer to an integer ID for serialization
    std::map<const RBFNode*, int> node_to_id;
    int current_id = 0;
    for (const auto& node : nodes) {
        node_to_id[&node] = current_id;
        j["nodes"].push_back({
            {"id", current_id},
            {"center", node.center}
        });
        current_id++;
    }

    // Iterate through nodes again to create edges
    // This avoids duplicate edges in the output
    for (const auto& node : nodes) {
        int source_id = node_to_id.at(&node);
        for (const auto& pair : node.neighbors) {
            const RBFNode* neighbor = pair.first;
            int target_id = node_to_id.at(neighbor);

            // To prevent duplicate edges (e.g., 0->1 and 1->0), we only
            // add an edge if the source ID is less than the target ID.
            if (source_id < target_id) {
                j["edges"].push_back({
                    {"source", source_id},
                    {"target", target_id}
                });
            }
        }
    }

    // Write to file
    std::ofstream o(filename);
    o << std::setw(4) << j << std::endl;
}
