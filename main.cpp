#include <iostream>
#include <vector>
#include <random>
#include "rbf_unit.h"

// Function to generate some sample data
std::vector<std::vector<double>> generate_sample_data(int num_points) {
    std::vector<std::vector<double>> data;
    std::mt19937 rng(1234); // Fixed seed for reproducibility
    std::uniform_real_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < num_points; ++i) {
        data.push_back({dist(rng), dist(rng)});
    }
    return data;
}

int main() {
    std::cout << "Starting GNG training..." << std::endl;

    GrowingNeuralGas gng;
    auto sample_data = generate_sample_data(5000);

    // Train the network
    for (const auto& data_point : sample_data) {
        gng.train(data_point);
    }

    std::cout << "Training complete. Network has " << gng.getNodeCount() << " nodes." << std::endl;

    // Export the final network state
    const std::string output_filename = "network.json";
    gng.export_to_json(output_filename);

    std::cout << "Network state exported to " << output_filename << std::endl;

    return 0;
}
