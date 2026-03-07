#include <html_escape/html_escape.hpp>

#include <cstdlib>
#include <iostream>
#include <string>

namespace
{

  void expect_true(bool condition, const std::string &message)
  {
    if (!condition)
    {
      std::cerr << "[FAIL] " << message << '\n';
      std::exit(1);
    }
  }

  void expect_contains(const std::string &text,
                       const std::string &expected,
                       const std::string &message)
  {
    if (text.find(expected) == std::string::npos)
    {
      std::cerr << "[FAIL] " << message << '\n';
      std::cerr << "Expected to find: " << expected << '\n';
      std::cerr << "Actual text:\n"
                << text << '\n';
      std::exit(1);
    }
  }

  void test_basic_escape()
  {
    const std::string input = "<b>Hello</b>";
    const std::string out = html_escape::escape(input);

    expect_contains(out, "&lt;b&gt;Hello&lt;/b&gt;", "should escape HTML tags");
  }

  void test_ampersand_escape()
  {
    const std::string input = "Tom & Jerry";
    const std::string out = html_escape::escape(input);

    expect_contains(out, "Tom &amp; Jerry", "should escape ampersand");
  }

  void test_quotes_escape()
  {
    const std::string input = "\"Hello\" 'World'";
    const std::string out = html_escape::escape(input);

    expect_contains(out, "&quot;Hello&quot;", "should escape double quotes");
    expect_contains(out, "&#39;World&#39;", "should escape single quotes");
  }

  void test_unescape()
  {
    const std::string input = "&lt;b&gt;Hello&lt;/b&gt;";
    const auto result = html_escape::unescape(input);

    expect_true(result.ok, "unescape should succeed");
    expect_contains(result.value, "<b>Hello</b>", "should decode HTML entities");
  }

  void test_unescape_amp()
  {
    const std::string input = "Tom &amp; Jerry";
    const auto result = html_escape::unescape(input);

    expect_true(result.ok, "unescape ampersand should succeed");
    expect_contains(result.value, "Tom & Jerry", "should decode ampersand");
  }

  void test_escape_attribute()
  {
    const std::string input = "John \"Admin\"";
    const std::string out = html_escape::escape_attribute(input);

    expect_contains(out, "&quot;Admin&quot;", "attribute escaping should escape quotes");
  }

  void test_strict_unescape_error()
  {
    html_escape::UnescapeOptions opt;
    opt.strict = true;

    const std::string input = "&unknown;";

    const auto result = html_escape::unescape(input, opt);

    expect_true(!result.ok, "strict mode should fail on unknown entity");
  }

  void run_all_tests()
  {
    test_basic_escape();
    test_ampersand_escape();
    test_quotes_escape();
    test_unescape();
    test_unescape_amp();
    test_escape_attribute();
    test_strict_unescape_error();
  }

} // namespace

int main()
{
  run_all_tests();

  std::cout << "html_escape basic tests passed\n";
  return 0;
}
