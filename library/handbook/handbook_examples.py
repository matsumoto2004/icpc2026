"""Display example comments as C++ inside a KACTL listing."""

import re
from textwrap import dedent, indent


EXAMPLE = re.compile(
    r"^/\*[ \t]+(?P<label>(?:用例|使用例|使い方)[^\n]*)\n"
    r"(?P<code>.*?)^\*/[ \t]*$",
    re.M | re.S,
)


def format_examples(source, *, for_listing=False):
    opening, closing = "/*", "*/"
    if for_listing:
        # Print the comment delimiters without putting the C++ lexer in
        # comment mode, so example keywords retain the implementation style.
        opening = "KACTLExampleStart"
        closing = "KACTLExampleEnd"

    def format_example(match):
        body = indent(dedent(match["code"]), "    ")
        return f"{opening} {match['label']}\n{body}{closing}"

    return EXAMPLE.sub(format_example, source)
