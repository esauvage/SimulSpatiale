#include "ReadConf.h"

vector<Corps> FileReader::GetCorpsFromFile(string filename) {
    vector<Corps> corps;
    string data;

    // Read from the text file
    ifstream ConfFile("conf.sconf");

    // Use a while loop together with the getline() function to read the file
    // line by line
    while (getline(ConfFile, data)) {
        // Output the text from the file
        cout << data;
    }
    cout << endl;

    // Close the file
    ConfFile.close();

    return corps;
}
