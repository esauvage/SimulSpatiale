#ifndef READ_CONF_H
#define READ_CONF_H

#include "corps.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class FileReader {
  public:
    vector<Corps> GetCorpsFromFile(string filename);
  private:
    vector<string> Split(string str, char delimiter);
    string TrierArg(vector<string> arg);
};

#endif // READ_CONF_H
