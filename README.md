# html_escape

Minimal HTML escaping utilities for C++.

`html_escape` provides a small deterministic toolkit for escaping
and decoding HTML entities in text.

Header-only. No dependencies.

## Download

https://vixcpp.com/registry/pkg/gk/html_escape

## Why html_escape?

Many applications need a safe way to render text inside HTML.

Common examples include:

- template engines
- server-side rendering
- static site generation
- email generation
- logging and reporting tools
- web frameworks

If user input is inserted directly into HTML without escaping,
it may break the page structure or introduce security risks
such as XSS (cross-site scripting).

HTML escaping converts special characters into safe HTML entities.

Example:

```text
Input:
<b>Hello & welcome</b>

Escaped output:
&lt;b&gt;Hello &amp; welcome&lt;/b&gt;
```

This allows text to be safely embedded in HTML documents.

## Features

- Escape common HTML characters
- Decode common HTML entities
- Attribute-safe escaping
- Deterministic behavior
- Header-only implementation
- No external dependencies

Characters escaped by default:

| Character | Escaped |
|----------|---------|
| `&` | `&amp;` |
| `<` | `&lt;` |
| `>` | `&gt;` |
| `"` | `&quot;` |
| `'` | `&#39;` |

Supported decoded entities:

- `&amp;`
- `&lt;`
- `&gt;`
- `&quot;`
- `&#39;`
- `&#x27;`
- `&apos;`

## Installation

### Using Vix Registry

```bash
vix add @gk/html_escape
vix deps
```

### Manual

```bash
git clone https://github.com/Gaspardkirira/html_escape.git
```

Add the `include/` directory to your project.

## Dependency

Requires C++17 or newer.

No external libraries required.

## Quick examples

### Basic escaping

```cpp
#include <html_escape/html_escape.hpp>

int main()
{
    std::string text = "<b>Hello & welcome</b>";

    std::string escaped = html_escape::escape(text);
}
```

Output:

```text
&lt;b&gt;Hello &amp; welcome&lt;/b&gt;
```

### Escaping HTML attributes

```cpp
#include <html_escape/html_escape.hpp>

int main()
{
    std::string value = "John \"Admin\"";

    std::string escaped = html_escape::escape_attribute(value);
}
```

Example usage:

```html
<div data-user="John &quot;Admin&quot;"></div>
```

### Decoding HTML entities

```cpp
#include <html_escape/html_escape.hpp>

int main()
{
    auto r = html_escape::unescape("&lt;b&gt;Hello&lt;/b&gt;");
}
```

Output:

```text
<b>Hello</b>
```

### Strict decoding

```cpp
#include <html_escape/html_escape.hpp>

int main()
{
    html_escape::UnescapeOptions opt;
    opt.strict = true;

    auto r = html_escape::unescape("&unknown;", opt);
}
```

Strict mode will return an error for unknown entities.

## API overview

Main types:

- `html_escape::Result`
- `html_escape::EscapeOptions`
- `html_escape::UnescapeOptions`

Escaping functions:

- `escape(text)`
- `escape_attribute(text)`

Decoding functions:

- `unescape(text)`
- `unescape_or_throw(text)`

## Typical workflow

Typical HTML escaping flow:

1. Receive text input
2. Escape special characters
3. Insert the escaped text into HTML

Example:

```text
User input:
<b>Hello</b>

Escaped output:
&lt;b&gt;Hello&lt;/b&gt;
```

The escaped text can now be safely embedded in HTML.

## Complexity

| Operation  | Time complexity |
|-----------|-----------------|
| Escaping   | O(n) |
| Unescaping | O(n) |

Where `n` is the input length.

The implementation focuses on predictable deterministic behavior.

## Design principles

- Deterministic behavior
- Minimal implementation
- Header-only simplicity
- No external dependencies

This library focuses strictly on HTML escaping utilities.

If you need:

- full HTML parsing
- DOM manipulation
- sanitization policies
- template engines

Build them on top of this layer.

## Tests

Run:

```bash
vix build
vix test
```

Tests verify:

- HTML escaping
- Attribute escaping
- Entity decoding
- Strict entity validation

## License

MIT License
Copyright (c) Gaspard Kirira

