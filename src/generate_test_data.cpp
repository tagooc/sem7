#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_set>
#include <filesystem>

/**
 * @brief Генерирует тестовые данные из CSV файла
 */
void generate_test_data(const std::string& input_file, 
                       const std::string& output_file, 
                       int max_requests = 10000) {
    
    std::ifstream infile(input_file);
    if (!infile.is_open()) {
        std::cerr << "Error: Cannot open input file: " << input_file << std::endl;
        return;
    }
    
    std::ofstream outfile(output_file);
    if (!outfile.is_open()) {
        std::cerr << "Error: Cannot open output file: " << output_file << std::endl;
        return;
    }
    
    std::string line;
    std::unordered_set<std::string> unique_ids;
    std::vector<std::string> video_ids;
    
    std::cout << "Reading from: " << input_file << std::endl;
    
    // Пропускаем заголовок
    std::getline(infile, line);
    std::cout << "Header: " << line.substr(0, 50) << "..." << std::endl;
    
    int line_count = 0;
    while (std::getline(infile, line) && video_ids.size() < max_requests) {
        line_count++;
        size_t pos = line.find(',');
        if (pos != std::string::npos) {
            std::string video_id = line.substr(0, pos);
            video_ids.push_back(video_id);
            unique_ids.insert(video_id);
        }
        
        if (line_count % 1000 == 0) {
            std::cout << "Processed " << line_count << " lines..." << std::endl;
        }
    }
    
    // Записываем в выходной файл
    for (const auto& id : video_ids) {
        outfile << id << "\n";
    }
    
    std::cout << "Generated " << video_ids.size() << " requests with " 
              << unique_ids.size() << " unique video IDs\n";
    std::cout << "Output file: " << output_file << std::endl;
}





int main() {
    // Попробуем разные пути
    std::vector<std::string> possible_paths = {
        "../data/USvideos.csv",    // из build
        "./data/USvideos.csv",     // из sem7 
        "data/USvideos.csv",       // из sem7
        "/Users/vladimirolejnik/bmstu/sem7/data/USvideos.csv"  // абсолютный
    };
    
    std::string found_path;
    for (const auto& path : possible_paths) {
        std::ifstream test_file(path);
        if (test_file.is_open()) {
            std::cout << "✓ File found: " << path << std::endl;
            found_path = path;
            test_file.close();
            break;
        } else {
            std::cout << "✗ Not found: " << path << std::endl;
        }
    }
    
    if (found_path.empty()) {
        std::cout << "ERROR: Cannot find USvideos.csv anywhere!" << std::endl;
        return 1;
    }
    
    std::string output_path = "data/test_sequence.txt";
    generate_test_data(found_path, output_path, 10000);
    return 0;
}