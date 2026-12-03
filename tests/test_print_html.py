"""Regression tests for the HTML mode and existing libparser CLI."""
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

PARSER = Path(__file__).resolve().parents[1] / "scripts" / "libparser.py"

SOURCE = """//// @url https://example.org/lib
//// @name Example
//// @expl 説明です
//// @shade lazy
//// @check https://example.org/check include check
//// ! include
#include <x>
//// end
int a = 1;


//// expl 説明文
//// comp O(log n)
int b = 2;

int c = 3;
//// !! lazy
int lazy1 = 4;
//// ! lazy
//// text 補足
int lazy2 = 5;
//// end
//// ! check
int forbidden = 10;
//// end


"""


def cli(src, *options):
    return subprocess.run(
        [sys.executable, str(PARSER), *options], input=src,
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, encoding="utf-8"
    )


class HtmlTests(unittest.TestCase):
    def test_cli_html_and_scope(self):
        h = cli(SOURCE, "--html")
        self.assertEqual(h.returncode, 0, h.stderr)
        self.assertIn("<h1>Example</h1>", h.stdout)
        self.assertNotIn("#include", h.stdout)
        self.assertNotIn("forbidden", h.stdout)
        self.assertIn("lazy1", h.stdout)
        self.assertIn("lazy2", h.stdout)
        self.assertEqual(h.stdout.count("code-row shaded"), 2)
        self.assertNotIn("example.org", h.stdout)

    def test_line_numbers_and_blank_trimming(self):
        h = cli(SOURCE, "--html")
        nums = [int(s) for s in re.findall(r'<span class="num">(\d+)</span>', h.stdout)]
        self.assertEqual(nums, [1, 2, 3, 4, 5, 6])
        self.assertIn("説明文", h.stdout)
        self.assertIn("計算量 O(log n)", h.stdout)
        self.assertNotIn(">comp ", h.stdout)

    def test_screen_two_columns_and_print_three_columns(self):
        h = cli(SOURCE, "--html")
        self.assertEqual(h.returncode, 0, h.stderr)
        self.assertIn('class="screen-layout"', h.stdout)
        self.assertIn('class="screen-code"', h.stdout)
        self.assertIn('class="screen-notes"', h.stdout)
        self.assertIn('grid-template-columns:minmax(0,65fr) minmax(310px,35fr)', h.stdout)
        self.assertIn('grid-template-columns:repeat(3,minmax(0,1fr))', h.stdout)
        self.assertIn('@page{size:A4 landscape;margin:0}', h.stdout)
        self.assertIn('id="print-pages"', h.stdout)
        self.assertIn('class="note-start"', h.stdout)
        self.assertIn('href="#line-2"', h.stdout)
        self.assertLess(h.stdout.index('data-no="6"'), h.stdout.index('class="note-start"'))
        self.assertIn('padding-left:2ch;text-indent:-2ch', h.stdout)

    def test_notes_are_attached_to_next_code_line(self):
        h = cli(SOURCE, "--html")
        self.assertEqual(h.returncode, 0, h.stderr)
        self.assertIn('href="#line-2"', h.stdout)
        self.assertIn('説明文', h.stdout)
        self.assertIn('計算量 O(log n)', h.stdout)
        self.assertIn('補足', h.stdout)
        self.assertNotIn('#include', h.stdout)

    def test_all_html_preserves_sections_and_unique_line_links(self):
        sys.path.insert(0, str(PARSER.parent))
        from print_html import render_all
        first = cli(SOURCE, "--html")
        second = cli(SOURCE.replace("@name Example", "@name Second"), "--html")
        self.assertEqual(first.returncode, 0, first.stderr)
        self.assertEqual(second.returncode, 0, second.stderr)
        html = render_all([first.stdout, second.stdout])
        self.assertIn("<title>Library_Cpp — All</title>", html)
        self.assertEqual(html.count('class="library-source"'), 2)
        self.assertIn('id="lib1-line-2"', html)
        self.assertIn('href="#lib1-line-2"', html)
        self.assertIn('id="lib2-line-2"', html)
        self.assertIn('href="#lib2-line-2"', html)
        self.assertNotIn('id="line-2"', html)

    def test_prime_spf_boost_is_optional_and_shaded(self):
        source = (PARSER.parents[1] / "src" / "prime.cpp").read_text(encoding="utf-8")
        self.assertNotIn("PRIME_SPF_BOOST", source)
        basic = cli(source, "-s", "include")
        boosted = cli(source, "-s", "include", "-s", "spf", "-s", "spf_boost")
        html = cli(source, "--html")
        for result in (basic, boosted, html):
            self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotIn("SPF _spf", basic.stdout)
        self.assertNotIn("struct SPF", basic.stdout)
        self.assertIn("struct SPF", boosted.stdout)
        self.assertIn("SPF _spf", boosted.stdout)
        self.assertIn("_spf.fact(n, r);", boosted.stdout)
        self.assertNotIn("_spf.fact(n, r);", basic.stdout)
        self.assertIn("code-row shaded", html.stdout)
        self.assertIn("_spf", html.stdout)

    def test_modint_extensions_are_optional_and_shaded(self):
        source = (PARSER.parents[1] / "src" / "ModInt.cpp").read_text(encoding="utf-8")
        basic = cli(source, "-s", "include")
        extended = cli(source, "-s", "include", "-s", "crt", "-s", "comb")
        html = cli(source, "--html")
        for result in (basic, extended, html):
            self.assertEqual(result.returncode, 0, result.stderr)
        self.assertNotIn("ll crt(", basic.stdout)
        self.assertNotIn("struct Comb", basic.stdout)
        self.assertIn("ll crt(", extended.stdout)
        self.assertIn("struct Comb", extended.stdout)
        self.assertIn("code-row shaded", html.stdout)
        self.assertRegex(html.stdout, r'<section class="note"><div class="target">.*?<code>ll crt\(')

    def test_copy_retains_indentation_and_escapes_source(self):
        source = '//// @name Copy\nstruct X {\n    string s = "<&";\n};\n'
        html = cli(source, "--html")
        self.assertEqual(html.returncode, 0, html.stderr)
        self.assertIn('data-code="    string s = &quot;&lt;&amp;&quot;;"', html.stdout)
        self.assertIn("navigator.clipboard.writeText(text)", html.stdout)
        self.assertIn("row.dataset.code", html.stdout)

    def test_all_excludes_base_and_debug_but_index_keeps_links(self):
        with tempfile.TemporaryDirectory() as directory:
            result = subprocess.run(
                [sys.executable, str(PARSER.parent / "build_site.py"), "--output", directory],
                capture_output=True, text=True,
            )
            self.assertEqual(result.returncode, 0, result.stderr)
            all_html = (Path(directory) / "all.html").read_text(encoding="utf-8")
            index = (Path(directory) / "index.html").read_text(encoding="utf-8")
            self.assertNotIn("<h1>base</h1>", all_html)
            self.assertNotIn("<h1>debug</h1>", all_html)
            self.assertIn('href="lib/base.html"', index)
            self.assertIn('href="lib/debug.html"', index)

    def test_tool_metadata_and_copy_source_without_execution(self):
        sys.path.insert(0, str(PARSER.parent))
        from build_site import render_tool
        source = ("# @name Tool's name\n# @expl 説明 & 概要\n"
                  "# @check https://example.invalid/not-executed\n"
                  "raise RuntimeError('must not execute')\n"
                  "# @name This is an ordinary comment after code\n")
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "sample.py"
            path.write_text(source, encoding="utf-8")
            metadata, html = render_tool(path)
        self.assertEqual(metadata, {"name": "Tool's name", "description": "説明 & 概要"})
        self.assertNotIn('data-code="# @name Tool', html)
        self.assertNotIn('data-code="# @expl', html)
        self.assertIn('data-code="# @check https://example.invalid/not-executed"', html)
        self.assertIn('data-code="# @name This is an ordinary comment after code"', html)
        self.assertIn("must not execute", html)

    def test_tool_without_metadata_and_python_highlighting(self):
        sys.path.insert(0, str(PARSER.parent))
        from build_site import render_tool
        from print_html import highlight
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "plain.py"
            path.write_text('from math import isqrt\nx = 8 // 2  # note\n', encoding="utf-8")
            metadata, html = render_tool(path)
        self.assertEqual(metadata, {"name": "plain", "description": ""})
        self.assertIn('<span class="kw">from</span>', html)
        self.assertIn('<span class="comment"># note</span>', html)
        self.assertNotIn('<span class="comment">//', html)
        self.assertIn('data-code="x = 8 // 2  # note"', html)
        self.assertIn('class="str">&quot;# string&quot;</span>', highlight('"# string"', "python"))

    def test_build_includes_tools_in_index_all_and_individual_pages(self):
        sys.path.insert(0, str(PARSER.parent))
        import build_site
        from unittest.mock import patch
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            sources, tools, output = root / "src", root / "tools", root / "dist"
            sources.mkdir()
            tools.mkdir()
            (sources / "same.cpp").write_text('//// @name Cpp\nint x;\n', encoding="utf-8")
            (tools / "same.py").write_text('# @name Python\nraise RuntimeError()\n', encoding="utf-8")
            with patch.object(build_site, "SOURCES", sources), patch.object(build_site, "TOOLS", tools):
                self.assertEqual(build_site.build(output), 2)
            self.assertTrue((output / "lib/same.html").exists())
            self.assertTrue((output / "tools/same.html").exists())
            self.assertIn('href="tools/same.html"', (output / "index.html").read_text())
            all_html = (output / "all.html").read_text()
            self.assertIn("<h1>Cpp</h1>", all_html)
            self.assertIn("<h1>Python</h1>", all_html)
            self.assertEqual(all_html.count('class="library-source"'), 2)

    def test_cpp_legacy_outputs(self):
        r = cli(SOURCE, "-s", "include")
        self.assertEqual(r.returncode, 0, r.stderr)
        self.assertIn("#include <x>", r.stdout)
        self.assertNotIn("int lazy1", r.stdout)
        self.assertEqual(cli(SOURCE, "-c").stdout.strip(), "1")
        self.assertEqual(cli(SOURCE, "-u").stdout.strip(), "https://example.org/lib")
        c = cli(SOURCE, "-c1")
        self.assertEqual(c.returncode, 0, c.stderr)
        self.assertIn("int forbidden", c.stdout)
        self.assertIn("https://example.org/check", c.stderr)

    def test_metadata_for_site_index(self):
        result = cli(SOURCE, "--metadata")
        self.assertEqual(result.returncode, 0, result.stderr)
        import json
        self.assertEqual(json.loads(result.stdout), {
            "name": "Example", "description": "説明です"
        })

    def test_html_escape_and_lexical_highlight(self):
        source = """//// @name X
bool a = (x < 5 && y > 0); // a&b
"""
        s = cli(source, "--html")
        self.assertEqual(s.returncode, 0, s.stderr)
        self.assertIn("&lt;", s.stdout)
        self.assertIn("&gt;", s.stdout)
        self.assertIn("&amp;&amp;", s.stdout)
        self.assertIn("a&amp;b", s.stdout)

    def test_unknown_shade_rejected(self):
        s = cli("//// @name X\n//// @shade lazy\nint a;\n", "--html")
        self.assertNotEqual(s.returncode, 0)
        self.assertIn("undefined scope", s.stderr)

    def test_included_scope_never_printed(self):
        s = cli("//// @name X\n//// @shade include\n//// ! include\nint a;\n//// end\n", "--html")
        self.assertNotEqual(s.returncode, 0)
        self.assertIn("not printable", s.stderr)

    def test_shade_works_even_before_declaration(self):
        s = cli("//// @shade extra\n//// @name X\n//// !! extra\nint x;\n", "--html")
        self.assertEqual(s.returncode, 0, s.stderr)
        self.assertIn("code-row shaded", s.stdout)

    def test_syntax_error_not_swallowed(self):
        s = cli("//// @expl Pollard's Rho\n//// @name X\n", "--html")
        self.assertNotEqual(s.returncode, 0)
        self.assertIn("No closing quotation", s.stderr)


if __name__ == "__main__":
    unittest.main()
