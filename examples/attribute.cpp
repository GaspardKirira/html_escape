#include <html_escape/html_escape.hpp>

#include <iostream>
#include <string>

namespace
{
  void run_attribute_example()
  {
    const std::string value = "John \"Admin\"";

    const std::string escaped = html_escape::escape_attribute(value);

    std::cout << "<div data-user=\"" << escaped << "\"></div>\n";
  }
}

int main()
{
  run_attribute_example();
}
