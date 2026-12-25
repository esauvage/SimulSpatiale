#ifndef READ_CONF_H
#define READ_CONF_H

#include "corps.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

class FileReader {
private:
  std::vector<std::string> Split(std::string str, char delimiter);

public:
  typedef struct ReturnValue {
    std::vector<Corps> corps;
    double G;
  } ReturnValue;

  ReturnValue GetCorpsFromFile(std::string filename);
};

#endif // READ_CONF_H
