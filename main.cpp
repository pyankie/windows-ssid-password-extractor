#include "extractor.cpp"
#include <iostream>

int add(int x) { return 0; }

int main() {

  ShellDataExtractor shell;
  shell.listRegisteredSsid();
  shell.listSsidWithPassword();

  cout << "Enter the ESSID number: ";
  int ssidNumber;
  cin >> ssidNumber;
  shell.getSsidDetail(ssidNumber);

  return 0;
}
