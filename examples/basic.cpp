#include <html_escape/html_escape.hpp>

#include <iostream>
#include <string>

namespace
{
  void run_basic_example()
  {
    const std::string input = "<b>Hello & Welcome</b>";

    const std::string escaped = html_escape::escape(input);

    std::cout << "Input:\n"
              << input << "\n\n";

    std::cout << "Escaped HTML:\n"
              << escaped << "\n";
  }
}

int main()
{
  run_basic_example();
}
