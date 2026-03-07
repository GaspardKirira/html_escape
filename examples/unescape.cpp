#include <html_escape/html_escape.hpp>

#include <iostream>
#include <string>

namespace
{
  void run_unescape_example()
  {
    const std::string html = "&lt;b&gt;Hello&lt;/b&gt; &amp; welcome";

    const auto result = html_escape::unescape(html);

    if (!result.ok)
    {
      std::cerr << "Error: " << result.error << '\n';
      return;
    }

    std::cout << "HTML:\n"
              << html << "\n\n";

    std::cout << "Decoded:\n"
              << result.value << "\n";
  }
}

int main()
{
  run_unescape_example();
}
