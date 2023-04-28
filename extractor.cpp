
#include "extractor.hpp"

void ShellDataExtractor::getSsidDetail(int listNumber) {
  string ssid;
  stringstream ssidStream(extractSsid());
  int currentSsid = 0;

  while (getline(ssidStream, ssid)) {
    currentSsid++;
    if (currentSsid == listNumber) {
      break;
    }
  }

  string passwordExtractorCommand =
      "netsh wlan show profile name=\"" + ssid + "\" key=clear";
  if (!ssid.empty()) {
    cout << endl << "Details for SSID: " << ssid << endl;
    system(passwordExtractorCommand.c_str());
  } else {
    cout << "Can not extract ssid from the ssidStream. " << endl;
  }
}

string ShellDataExtractor::extractPassword() {
  stringstream ssidStream(extractSsid());
  stringstream passwordStream;
  string ssid;
  string password;
  string passwordLine;
  streampos subStringPosition;

  FILE *pipe;
  size_t parseStartPoint = 0;
  while (getline(ssidStream, ssid)) {
    string passwordExtractorCommand =
        "netsh wlan show profile name=\"" + ssid + "\" key=clear";
    pipe = popen(passwordExtractorCommand.c_str(), "r");
    array<char, 128> passwordBuffer;
    while (fgets(passwordBuffer.data(), passwordBuffer.size(), pipe) !=
           nullptr) {
      passwordLine = passwordBuffer.data();
      subStringPosition = toLowerCase(passwordLine).find("key content");
      if (subStringPosition != string::npos) {
        parseStartPoint = passwordLine.find(":");
        password = passwordLine.substr(parseStartPoint + 2);
        passwordStream << password;
      }
    }
  }
  pclose(pipe);

  return passwordStream.str();
}

ShellDataExtractor::~ShellDataExtractor() {
  // cout << "Destructor called. " << endl;
}

void ShellDataExtractor::listRegisteredSsid() {
  string ssid;
  stringstream ssidStream(extractSsid());
  extractedCredentials.open("credentials.txt", ios::out);
  extractedCredentials << ssidStream.str();
  int ssidCounter = 0;
  cout << setw(15) << "ESSID No." << setw(20) << "ESSID" << endl;
  while (getline(ssidStream, ssid)) {
    cout << setw(10) << ssidCounter + 1 << setw(40) << ssid << endl << endl;
    ssidCounter++;
  }
  extractedCredentials.close();
}

void ShellDataExtractor::listSsidWithPassword() {
  stringstream passwordStream(extractPassword());
  stringstream ssidStream(extractSsid());

  string ssid;
  string password;
  string singleLineBreaker = "-------------------------------------------------"
                             "------------------------------";
  string doubleLineBreaker = "================================================="
                             "==============================";
  cout << doubleLineBreaker << endl;
  cout << setw(10) << "SSID No." << setw(20) << "SSID" << setw(40) << "PASSWORD"
       << endl;
  cout << doubleLineBreaker << endl << endl;
  int ssidNumber = 0;
  while (getline(ssidStream, ssid) && getline(passwordStream, password)) {
    ssidNumber++;
    cout << setw(5) << ssidNumber << "." << setw(35) << ssid << setw(30)
         << password << endl
         << singleLineBreaker << endl;
  }
}

string ShellDataExtractor::extractSsid() {
  stringstream ssidStream;
  string ssid;
  const char *commandForSsid = "netsh wlan show profile";
  FILE *ssidPipe = popen(commandForSsid, "r");

  if (!ssidPipe) {
    throw ios_base::failure("Unable to open pipe to extract ssid");
  }

  string temp;
  array<char, 128> ssidBuffer;
  size_t parseStartPoint = 0;
  while (fgets(ssidBuffer.data(), ssidBuffer.size(), ssidPipe) != nullptr) {
    temp = ssidBuffer.data();
    streampos subStringPosition = toLowerCase(temp).find("all user profile");
    if (subStringPosition != string::npos) {
      parseStartPoint = temp.find(":");
      ssid = temp.substr(parseStartPoint + 2);
      ssidStream << ssid;
    }
  }
  pclose(ssidPipe);
  return ssidStream.str();
}

string ShellDataExtractor::toLowerCase(const string &text) {
  string lowerCase;
  for (int i = 0; i < text.size(); i++) {
    lowerCase += tolower(text[i]);
  }
  return lowerCase;
}
