
#ifndef EXTRACTOR_H
#define EXTRACTOR_H

#include <array>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

using namespace std;

class ShellDataExtractor {
public:
  void listRegisteredSsid();
  void getSsidDetail(int listNumber);
  void listSsidWithPassword();
  ~ShellDataExtractor();

private:
  string toLowerCase(const string &text);
  string extractSsid();
  string extractPassword();
  ofstream extractedCredentials;
};

#endif // EXTRACTOR_H
