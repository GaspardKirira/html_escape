/**
 * @file html_escape.hpp
 * @brief Minimal HTML escaping and unescaping utilities for C++.
 *
 * `html_escape` provides a small, deterministic, header-only toolkit for
 * escaping text for safe HTML output and decoding common HTML entities back
 * into plain text.
 *
 * This library is intentionally simple and focuses on the most common needs of
 * web applications, template engines, static site generators, email rendering,
 * logging pipelines, and text formatting utilities.
 *
 * Supported escaping:
 * - `&`  -> `&amp;`
 * - `<`  -> `&lt;`
 * - `>`  -> `&gt;`
 * - `"`  -> `&quot;`
 * - `'`  -> `&#39;`
 *
 * Supported unescaping:
 * - `&amp;`
 * - `&lt;`
 * - `&gt;`
 * - `&quot;`
 * - `&#39;`
 * - `&#x27;`
 * - `&apos;`
 *
 * Design goals:
 * - Header-only and dependency-free
 * - Deterministic behavior
 * - Minimal API surface
 * - Safe default escaping for common HTML contexts
 * - Practical utility for open source and production usage
 *
 * Non-goals:
 * - Full HTML parser behavior
 * - Full entity database support
 * - Context-aware escaping for CSS, JavaScript, or URLs
 * - DOM parsing or sanitization
 *
 * Notes:
 * - This library escapes text for HTML text/content contexts.
 * - It does not sanitize arbitrary HTML.
 * - It does not replace a full security policy or HTML sanitizer.
 *
 * Requirements: C++17+
 */

#ifndef HTML_ESCAPE_HTML_ESCAPE_HPP
#define HTML_ESCAPE_HTML_ESCAPE_HPP

#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace html_escape
{
  /**
   * @brief Result type used by non-throwing APIs.
   */
  struct Result
  {
    bool ok = false;
    std::string value;
    std::string error;

    /**
     * @brief Create a successful result.
     */
    static Result success(std::string text)
    {
      return Result{true, std::move(text), {}};
    }

    /**
     * @brief Create a failed result.
     */
    static Result failure(std::string message)
    {
      return Result{false, {}, std::move(message)};
    }
  };

  /**
   * @brief Options controlling escaping behavior.
   */
  struct EscapeOptions
  {
    /**
     * @brief Escape ampersands (`&`).
     */
    bool escape_ampersand = true;

    /**
     * @brief Escape less-than (`<`).
     */
    bool escape_less_than = true;

    /**
     * @brief Escape greater-than (`>`).
     */
    bool escape_greater_than = true;

    /**
     * @brief Escape double quotes (`"`).
     */
    bool escape_double_quote = true;

    /**
     * @brief Escape single quotes (`'`).
     */
    bool escape_single_quote = true;
  };

  /**
   * @brief Options controlling unescaping behavior.
   */
  struct UnescapeOptions
  {
    /**
     * @brief Fail if an entity starts with `&` but is not recognized.
     *
     * When false, unknown entities are preserved as-is.
     */
    bool strict = false;
  };

  namespace detail
  {
    inline bool starts_with(std::string_view text, std::size_t pos, std::string_view token) noexcept
    {
      return pos + token.size() <= text.size() &&
             text.substr(pos, token.size()) == token;
    }

    inline void append_escaped_char(std::string &out, char ch, const EscapeOptions &opt)
    {
      switch (ch)
      {
      case '&':
        if (opt.escape_ampersand)
          out += "&amp;";
        else
          out.push_back(ch);
        break;
      case '<':
        if (opt.escape_less_than)
          out += "&lt;";
        else
          out.push_back(ch);
        break;
      case '>':
        if (opt.escape_greater_than)
          out += "&gt;";
        else
          out.push_back(ch);
        break;
      case '"':
        if (opt.escape_double_quote)
          out += "&quot;";
        else
          out.push_back(ch);
        break;
      case '\'':
        if (opt.escape_single_quote)
          out += "&#39;";
        else
          out.push_back(ch);
        break;
      default:
        out.push_back(ch);
        break;
      }
    }

    inline Result unescape_impl(std::string_view input, const UnescapeOptions &opt)
    {
      std::string out;
      out.reserve(input.size());

      for (std::size_t i = 0; i < input.size(); ++i)
      {
        if (input[i] != '&')
        {
          out.push_back(input[i]);
          continue;
        }

        if (starts_with(input, i, "&amp;"))
        {
          out.push_back('&');
          i += 4;
          continue;
        }

        if (starts_with(input, i, "&lt;"))
        {
          out.push_back('<');
          i += 3;
          continue;
        }

        if (starts_with(input, i, "&gt;"))
        {
          out.push_back('>');
          i += 3;
          continue;
        }

        if (starts_with(input, i, "&quot;"))
        {
          out.push_back('"');
          i += 5;
          continue;
        }

        if (starts_with(input, i, "&#39;"))
        {
          out.push_back('\'');
          i += 4;
          continue;
        }

        if (starts_with(input, i, "&#x27;"))
        {
          out.push_back('\'');
          i += 5;
          continue;
        }

        if (starts_with(input, i, "&apos;"))
        {
          out.push_back('\'');
          i += 5;
          continue;
        }

        if (opt.strict)
        {
          return Result::failure("html_escape: unknown HTML entity at position " + std::to_string(i));
        }

        out.push_back('&');
      }

      return Result::success(std::move(out));
    }

  } // namespace detail

  /**
   * @brief Escape text for safe insertion into HTML.
   *
   * This function replaces the most common special characters with HTML
   * entities.
   *
   * @param input Plain text input.
   * @param opt Escaping options.
   * @return Escaped HTML-safe string.
   */
  inline std::string escape(std::string_view input, const EscapeOptions &opt = {})
  {
    std::string out;
    out.reserve(input.size());

    for (char ch : input)
      detail::append_escaped_char(out, ch, opt);

    return out;
  }

  /**
   * @brief Unescape common HTML entities.
   *
   * This is the primary non-throwing API for HTML entity decoding.
   *
   * @param input HTML-escaped input text.
   * @param opt Unescaping options.
   * @return Result containing the decoded text or an error.
   */
  inline Result unescape(std::string_view input, const UnescapeOptions &opt = {})
  {
    return detail::unescape_impl(input, opt);
  }

  /**
   * @brief Unescape common HTML entities and throw on error.
   *
   * @param input HTML-escaped input text.
   * @param opt Unescaping options.
   * @return Decoded plain text.
   * @throws std::runtime_error if decoding fails in strict mode.
   */
  inline std::string unescape_or_throw(std::string_view input, const UnescapeOptions &opt = {})
  {
    const Result r = unescape(input, opt);
    if (!r.ok)
      throw std::runtime_error(r.error);
    return r.value;
  }

  /**
   * @brief Escape a string for safe use in HTML attribute values.
   *
   * This helper uses the default escaping behavior, which includes quotes.
   *
   * @param input Plain text input.
   * @return Escaped text suitable for common quoted HTML attributes.
   */
  inline std::string escape_attribute(std::string_view input)
  {
    EscapeOptions opt;
    opt.escape_ampersand = true;
    opt.escape_less_than = true;
    opt.escape_greater_than = true;
    opt.escape_double_quote = true;
    opt.escape_single_quote = true;
    return escape(input, opt);
  }

} // namespace html_escape

#endif // HTML_ESCAPE_HTML_ESCAPE_HPP
