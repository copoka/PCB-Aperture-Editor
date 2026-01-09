#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <cstdlib> // for rename

using namespace std;

bool is_rs274x(const string& filename) {
    ifstream file(filename);
    if (!file) return false;
    string line;
    while (getline(file, line)) {
        if (line.find('%') != string::npos) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Usage: " << argv[0] << " <aperture_number> <file>" << endl;
        return 1;
    }
    int aperture = stoi(argv[1]);
    string filename = argv[2];
    
    if (!is_rs274x(filename)) {
        cout << "File is not in RS-274-X format" << endl;
        return 1;
    }
    
    string add_pattern = "%ADD" + to_string(aperture) + ".*%";
    string d_pattern = "^D" + to_string(aperture) + "\\*$";
    
    ifstream infile(filename);
    if (!infile) {
        cout << "Cannot open file" << endl;
        return 1;
    }
    
    string outfile_name = filename + ".new";
    ofstream outfile(outfile_name);
    
    string line;
    bool skip = false;
    
    while (getline(infile, line)) {
        // Check if it's ADD
        if (regex_match(line, regex(add_pattern))) {
            // skip this line
            continue;
        }
        
        // Check if it's Dxx*
        regex d_regex("^D([0-9]+)\\*$");
        smatch match;
        if (regex_match(line, match, d_regex)) {
            int d_num = stoi(match[1]);
            if (d_num == aperture) {
                skip = true;
                continue;
            } else if (d_num >= 10) { // new aperture
                skip = false;
            }
        }
        
        if (!skip) {
            outfile << line << endl;
        }
    }
    
    infile.close();
    outfile.close();
    
    // Replace original
    if (rename(outfile_name.c_str(), filename.c_str()) != 0) {
        cout << "Error replacing file" << endl;
        return 1;
    }
    
    cout << "Aperture " << aperture << " removed successfully" << endl;
    return 0;
}