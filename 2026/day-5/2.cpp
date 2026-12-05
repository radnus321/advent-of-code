#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

constexpr int OP_APPEND = 0, OP_MUL = -1, OP_DIV = -2, OP_OCT = -3,
              OP_BKSP = -4;

constexpr size_t MAX_DIGITS = 4;

struct Button {
  int value;
  int op;
};

Button parseButton(const std::string &str) {
  const int n = str.length();
  const int value = str[n - 2] - '0';
  if (n == 3)
    return {value, OP_APPEND};
  switch (str[1]) {
  case '*':
    return {value, OP_MUL};
  case '/':
    return {value, OP_DIV};
  case 'o':
    return {-1, OP_OCT};
  case 'b':
    return {-1, OP_BKSP};
  default:
    return {value, str[1]};
  }
}

std::vector<Button> parseAndCollectButtons(const std::string &line) {
  size_t idx = 0;
  std::vector<Button> parsed_input;
  size_t spacePos;
  while ((spacePos = line.find(' ', idx)) != std::string::npos) {
    parsed_input.push_back(parseButton(line.substr(idx, spacePos - idx)));
    idx = spacePos + 1;
  }
  parsed_input.push_back(parseButton(line.substr(idx)));
  return parsed_input;
}

std::string normalize(const std::string &s) {
  const size_t first = s.find_first_not_of('0');
  return first == std::string::npos ? "0" : s.substr(first);
}

std::string applyOp(std::string curr_value, const Button &button) {
  switch (button.op) {
  case OP_APPEND:
    curr_value.push_back('0' + button.value);
    break;
  case OP_MUL:
    curr_value = std::to_string(std::stoi(curr_value) * button.value);
    break;
  case OP_DIV:
    curr_value = std::to_string(std::stoi(curr_value) / button.value);
    break;
  case OP_OCT: {
    std::stringstream oct_value;
    oct_value << std::oct << std::stoi(curr_value);
    curr_value = oct_value.str();
    break;
  }
  case OP_BKSP:
    curr_value.pop_back();
    break;
  default: {
    const char c1 = button.op, c2 = '0' + button.value;
    std::replace(curr_value.begin(), curr_value.end(), c1, c2);
    break;
  }
  }
  return normalize(curr_value);
}

void findAllPossibleAnswers(const std::vector<Button> &buttons,
                            std::unordered_set<std::string> &seen_numbers) {
  std::queue<std::string> numbers_to_process;
  seen_numbers.insert("0");
  numbers_to_process.push("0");

  while (!numbers_to_process.empty()) {
    const std::string curr_value = numbers_to_process.front();
    numbers_to_process.pop();

    for (const Button &button : buttons) {
      const std::string next_value = applyOp(curr_value, button);
      if (next_value.length() > MAX_DIGITS)
        continue;
      if (seen_numbers.insert(next_value).second)
        numbers_to_process.push(next_value);
    }
  }
}

int main() {
  std::string line;
  std::ifstream inputStream("input.txt");
  std::getline(inputStream, line);
  std::unordered_set<std::string> seen_numbers;

  const std::vector<Button> parsed_input = parseAndCollectButtons(line);
  findAllPossibleAnswers(parsed_input, seen_numbers);

  int total = 0;
  for (const std::string &s : seen_numbers)
    total += std::stoi(s);

  std::cout << total << std::endl;

  return 0;
}
