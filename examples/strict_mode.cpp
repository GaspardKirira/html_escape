#include <html_escape/html_escape.hpp>

#include <iostream>
#include <string>

namespace
{
  void run_strict_mode_example()
  {
    html_escape::UnescapeOptions opt;
    opt.strict = true;

    const std::string text = "&unknown;";

    const auto result = html_escape::unescape(text, opt);

    if (!result.ok)
    {
      std::cout << "Strict mode error:\n"
                << result.error << '\n';
      return;
    }

    std::cout << result.value << '\n';
  }
}

int main()
{
  run_strict_mode_example();
}
