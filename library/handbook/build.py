#!/usr/bin/env python3
"""Build the personal reference using the checked-out KACTL TeX sources."""

import argparse
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import tempfile
from textwrap import dedent

from handbook_examples import EXAMPLE, format_examples


HERE = Path(__file__).resolve().parent
LIBRARY = HERE.parent
ROOT = LIBRARY.parent
KACTL = ROOT / "kactl"
PERSONAL_KACTL = ROOT / "kactl-personal"
WORK = ROOT / ".build" / "personal-kactl"
OUTPUT = ROOT / "output" / "pdf" / "personal-kactl.pdf"

PERSONAL = {
    "Data structures": (
        "data_structure",
        "coordinate_compression lazy_seg weighted_uf wavelet_matrix "
        "merge_sort_tree li_chao persistent_seg DST inversion_count pbds_tree",
        r"静的な区間順位は Wavelet Matrix、ノードごとの整列済み区間も使うなら "
        r"Merge Sort Tree。任意の結合則のある演算で区間を集約するなら DST。"
        r"線分を追加して固定座標で最小値を取るなら Li Chao、直線追加と"
        r"最大値クエリなら KACTL の LineContainer。",
    ),
    "Graph": (
        "graph",
        "euler_tour rerooting centroid_decomp vertex_coloring link_cut_tree",
        r"部分木を半開区間で扱うなら Euler Tour、パスを扱うなら KACTL の HLD。"
        r"根を変えた木 DP には Rerooting、動的な最近点には Centroid Decomposition。"
        r"頂点彩色は 2 色判定、貪欲法、少数頂点での最小彩色に対応。",
    ),
    "Mathematics": (
        "math",
        "modint modint_manyfunc combination divisor_transform "
        "divisor_transform_simple fps",
        r"先に Mod を一つ選んで書く。普段は最小版、入出力や複合代入が必要なら機能追加版を使う。"
        r"二項係数と FPS はその Mod を使う。FPS の法は $998244353$。"
        r"約数・倍数変換は、速度重視なら素数版、追加領域と実装の単純さを重視するなら直接版。",
    ),
    "Strings": (
        "string",
        "suffix_array suffix_array_simple trie suffix_automaton",
        r"Suffix Array は $O(N\log N)$ 版と比較ソート版から選ぶ。"
        r"自作版はバイト 0 を含められる。辞書の前方一致には Trie、"
        r"部分文字列の種類数・出現回数には Suffix Automaton。",
    ),
    "Utilities": (
        "misc",
        "debug random to_binary_string",
        "",
    ),
}

IMPORT_HEADER = re.compile(r"^([ \t]*\\kactlimport\{)([^}]+\.h)(\})", re.M)
TEMPLATE_IMPORT = r"\kactlimport[-l rawcpp]{template.cpp}"
LEGACY_REP_NOTE = r"この冊子の \texttt{rep} は KACTL と同じ \texttt{int} 型で回す。"
REP_NOTE = r"この冊子の \texttt{rep} と \texttt{rrep} は \texttt{int} 型で回す。"

TEX_ESCAPE = str.maketrans({
    "\\": r"\textbackslash{}",
    "_": r"\_",
    "%": r"\%",
    "#": r"\#",
    "$": r"\$",
    "&": r"\&",
    "{": r"\{",
    "}": r"\}",
    "~": r"\textasciitilde{}",
    "^": r"\textasciicircum{}",
})

NOTES = r"""
\subsection*{Using this handbook}
各コードの末尾に \texttt{/* ... */} で囲み、字下げした用例を掲載。
試すときは中身を取り出し、特記がなければ \texttt{main} 内に置く。
掲載ハッシュは用例を除いた実装部分の照合用。
掲載コードは GNU C++20 の型定義より後、\texttt{main} より前に置き、左側に表示された
依存ヘッダの定義を先に取り込む。用途ごとに必要な実装を選ぶ。
同じ名前の異なる実装を併用するときは改名する。
""" + REP_NOTE + r"""
\par
\href{https://github.com/kth-competitive-programming/kactl}{KACTL 原本}と
\href{https://github.com/matsumoto2004/icpc2026/tree/main/library}{自作ライブラリのソース}に
著者・ライセンス・出典を記載。KACTL 由来の実装もソースの出典コメントを参照。
"""

def read_examples():
    examples = {}
    for entry in (HERE / "kactl_examples.txt").read_text().split("@@ ")[1:]:
        name, _, snippet = entry.partition("\n")
        snippet = snippet.strip()
        if name in examples or not snippet or "*/" in snippet:
            raise ValueError(f"Invalid example for {name}")
        examples[name] = snippet
    return examples


def prepare_contest_template(contest, yunlin):
    if not yunlin:
        chapter = contest / "chapter.tex"
        source = chapter.read_text()
        if LEGACY_REP_NOTE in source:
            source = source.replace(LEGACY_REP_NOTE, REP_NOTE)
        elif r"\subsection*{Using this handbook}" not in source:
            source = source.replace(TEMPLATE_IMPORT, NOTES + "\n" + TEMPLATE_IMPORT)
        chapter.write_text(source)

    source = (ROOT / "template.cpp").read_text()
    source = source.replace(
        "#include <bits/stdc++.h>", "#include <bits/stdc++.h>\n#include <cassert>",
    )
    source = source.replace("for (ll i =", "for (int i =", 2)
    # Check the lower bound before decrementing, including when it is INT_MIN.
    source = source.replace(
        "for (ll i = (ll)(n) - 1; i >= 0; --i)",
        "for (int i = (n); i > 0 && (--i, true);)",
    ).replace(
        "for (ll i = (ll)(b) - 1; i >= (ll)(a); --i)",
        "for (int i = (b); i > (int)(a) && (--i, true);)",
    )
    (contest / "template.cpp").write_text(format_examples(
        source.rstrip()
        + "\n\n/* 用例（main 内）\n"
        + "int n; cin >> n;\nvi a(n); for (int& x : a) cin >> x;\n"
        + "sort(all(a));\n*/\n"
    ))


def prepare_kactl(content, examples):
    bashrc = content / "contest" / ".bashrc"
    bashrc.write_text(
        "# ranges などを使う場合は C++20 対応の GCC で\n"
        "# 下の -std=c++17 を -std=c++20 に変更する。\n"
        + bashrc.read_text()
    )
    numerical = content / "numerical" / "chapter.tex"
    numerical.write_text(numerical.read_text().replace(
        r"% \kactlimport{MatrixInverse-mod.h}",
        r"\kactlimport{MatrixInverse-mod.h}",
    ))
    graph = content / "graph" / "chapter.tex"
    graph.write_text(graph.read_text().replace("Erdős–Gallai", r"Erd\H{o}s--Gallai"))

    seen = set()
    for chapter in content.glob("*/chapter.tex"):
        for match in IMPORT_HEADER.finditer(chapter.read_text()):
            name = f"{chapter.parent.name}/{match[2]}"
            seen.add(name)
            snippet = examples[name]
            header = content / name
            source = header.read_text().rstrip()
            if name == "data-structures/SegmentTree.h":
                # The local checkout carries longer notes inside the class.
                source = re.sub(r"(?ms)^\t/\* (?:汎用の区間境界探索|用例：左から).*?^\t\*/\n", "", source)
            elif name == "number-theory/ModularArithmetic.h":
                source = source.replace("//結合法則が死んでる可能性あり\n", "")
            elif name == "number-theory/ModSqrt.h":
                source = source.replace('"ModPow.h"', '"ModMulLL.h"')
            elif name == "number-theory/ModInverse.h":
                source = source.replace("ll* inv = new ll[LIM] - 1;", "vl inv(LIM);")
            elif name == "data-structures/LazySegmentTree.h":
                source = source.replace('#include "../various/BumpAllocator.h"\n', "")
            elif name == "geometry/CirclePolygonIntersection.h":
                source = source.replace('"../../content/geometry/Point.h"', '"Point.h"')
            elif name == "numerical/FastSubsetTransform.h":
                # Keep OR/XOR alternatives commented in the listing just as
                # they are in the header, including XOR-only normalization.
                source = source.replace(" /// include-line", "")
            elif name == "strings/SuffixTree.h":
                # LCS adds two separator characters, and the fixed arrays
                # are too large for a typical main-thread stack.
                source = source.replace("ALPHA = 26", "ALPHA = 28").replace(
                    "\t\tSuffixTree st(", "\t\tauto st = make_unique<SuffixTree>(",
                ).replace("st.lcs(", "st->lcs(").replace("return st.best;", "return st->best;")
            header.write_text(format_examples(source + "\n\n/* 用例\n" + snippet + "\n*/\n"))
    if seen != set(examples):
        raise ValueError(f"Examples without a listing: {sorted(set(examples) - seen)}")


def ensure_kactl_copy():
    # Initialize once. Subsequent builds use the edited copy as their source.
    if PERSONAL_KACTL.is_dir():
        return
    with tempfile.TemporaryDirectory(dir=WORK) as temp:
        copy = Path(temp) / PERSONAL_KACTL.name
        shutil.copytree(KACTL, copy, ignore=shutil.ignore_patterns(
            ".git", "build", "kactl.pdf", "test-session.pdf",
        ))
        prepare_kactl(copy / "content", read_examples())
        try:
            copy.rename(PERSONAL_KACTL)
        except OSError:
            if not PERSONAL_KACTL.is_dir():
                raise


def prepare_link_cut_reference(header):
    source = header.read_text()
    marker = "pKACTLLinkCutPage"
    if marker in source:
        return
    # Existing personal copies may predate this cross-reference.
    example = EXAMPLE.search(source)
    if example is None:
        return
    lines = read_examples()["graph/LinkCutTree.h"].splitlines()
    reference = next(line for line in lines if marker in line)
    end = example.end("code")
    header.write_text(source[:end] + f"    {reference}\n" + source[end:])


def prepare_yunlin(content):
    # Use the upstream chapter manifests and the original Usage captions.
    # Drop only the per-listing examples added for the longer personal edition.
    for chapter in (KACTL / "content").glob("*/chapter.tex"):
        dest = content / chapter.parent.name / chapter.name
        source = chapter.read_text().replace("Erdős–Gallai", r"Erd\H{o}s--Gallai")
        dest.write_text(source)
        for header in IMPORT_HEADER.findall(source):
            listing = dest.parent / header[1]
            listing.write_text(EXAMPLE.sub("", listing.read_text()).rstrip() + "\n")

    # Print the implementation and the example policies in separate columns.
    lazy = content / "personal" / "lazy_seg.hpp"
    source = lazy.read_text()
    examples = list(EXAMPLE.finditer(source))
    lazy.write_text(source[:examples[0].start()].rstrip() + "\n")
    # The affine and inversion-count policies are the two longest examples.
    for name, group in (("basic", examples[:-2]), ("advanced", examples[-2:])):
        sections = []
        for example in group:
            title = example["label"].removeprefix("用例（").removesuffix("）").split("。", 1)[0]
            sections.append(
                rf"\subsection*{{{title.translate(TEX_ESCAPE)}}}" + "\n"
                + r"\begin{lstlisting}" + "\n"
                + dedent(example["code"]).rstrip() + "\n"
                + r"\end{lstlisting}"
            )
        lazy.with_name(f"lazy_seg_{name}.tex").write_text("\n\n".join(sections) + "\n")


def prepare_personal(directory):
    directory.mkdir()
    chapter = [r"\chapter{Personal library}"]
    seen = set()
    for title, (folder, names, guide) in PERSONAL.items():
        chapter.extend([rf"\section{{{title}}}", guide, ""])
        for name in names.split():
            path = LIBRARY / folder / f"{name}.hpp"
            seen.add(path)
            source = path.read_text()
            if not EXAMPLE.search(source):
                raise ValueError(f"Missing example in {path}")

            # Standard-library facilities come from the contest template.
            # Local includes remain in the KACTL dependency caption.
            source = re.sub(r"^// Source: https://github\.com/matsumoto2004/icpc2026\n", "", source, flags=re.M)
            source = re.sub(r"^// https://github\.com/kth-competitive-programming/[^\n]+\n", "", source, flags=re.M)
            source = re.sub(r"^#include <(?!ext/|ranges>)[^>]+>\n", "", source, flags=re.M)
            source = re.sub(r"^(#include <(?:ext/[^>]+|ranges)>)$", r"\1 /// keep-include", source, flags=re.M)
            doc = re.match(r"/\*\*\n(.*?) \*/\n", source, flags=re.S)
            if doc:
                # Personal headers use plain text. Keep their contracts as
                # prose above the listing, with KACTL's usual description layout.
                lines = [
                    re.sub(r"^(?:Description|Source): ", "", line.strip().removeprefix("* "))
                    for line in doc[1].splitlines()
                ]
                lines = [line for line in lines if not line.startswith("https://")]
                description = " ".join(lines).translate(TEX_ESCAPE)
                source = source[doc.end():]
            else:
                description = ""
            metadata = f"/**\n * Author: ICPC Templates & Library\n * Description: {description}\n */\n"
            (directory / path.name).write_text(metadata + source)
            chapter.append(rf"\kactlimport{{{path.name}}}")
    if seen != set(LIBRARY.glob("*/*.hpp")):
        missing = set(LIBRARY.glob("*/*.hpp")) - seen
        raise ValueError(f"Personal headers missing from contents: {sorted(missing)}")
    (directory / "chapter.tex").write_text("\n".join(chapter) + "\n")


def gnu_cpp_wrapper(stage, compiler):
    # Apple's cpp is Clang; KACTL's hash.sh uses GNU -fpreprocessed.
    # Use the original hash script with a GNU preprocessor on every platform.
    bindir = stage / "bin"
    bindir.mkdir()
    wrapper = bindir / "cpp"
    wrapper.write_text(f'#!/bin/sh\nexec {shlex.quote(compiler)} -E -x c++ "$@" -\n')
    wrapper.chmod(0o755)
    return bindir


def prepare_listings(directory):
    shutil.copyfile(HERE / "handbook_examples.py", directory / "handbook_examples.py")
    preprocessor = directory / "preprocessor.py"
    source = preprocessor.read_text()
    # Format only the listings, after the original code has been hashed.
    # The Japanese examples take the place of KACTL's Usage captions.
    raw_caption = r'''        caption_text = "%d lines" % len(source.split("\n"))
        if listingslang == "C++":
            result = subprocess.run(
                ["sh", "content/contest/hash.sh"], input=source, text=True,
                check=True, capture_output=True,
            )
            caption_text = result.stdout.strip() + ", " + caption_text
        print(r"\rightcaption{%s}" % caption_text, file=outstream)'''
    for old, new in (
        ("import subprocess", "import subprocess\nfrom handbook_examples import format_examples"),
        ("    # Produce output", "    formatted = format_examples(nsource, for_listing=True)\n    # Produce output"),
        ('if commands.get("Usage"):', 'if commands.get("Usage") and formatted == nsource:'),
        ("out.append(nsource)", "out.append(formatted)"),
        (r'        print(r"\rightcaption{%d lines}" % len(source.split("\n")), file=outstream)', raw_caption),
        ("print(source, file=outstream)", "print(format_examples(source, for_listing=True), file=outstream)"),
    ):
        if source.count(old) != 1:
            raise ValueError(f"KACTL's listing preprocessor has changed: {old}")
        source = source.replace(old, new)
    preprocessor.write_text(source)


def build(compiler, output, yunlin=False):
    WORK.mkdir(parents=True, exist_ok=True)
    ensure_kactl_copy()
    cache = WORK / "tex-cache"
    (cache / "luatex-cache" / "generic").mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=WORK) as temp:
        stage = Path(temp)
        content = stage / "content"
        shutil.copytree(PERSONAL_KACTL / "content", content)
        prepare_personal(content / "personal")
        if yunlin:
            prepare_yunlin(content)
        else:
            prepare_link_cut_reference(content / "graph" / "LinkCutTree.h")
        prepare_contest_template(content / "contest", yunlin)
        style = content / "tex" / "kactlpkg.sty"
        latex = style.read_text()
        latex = latex.replace(
            r"{\large #2}",
            r"{\large\texttt{\detokenize{#2}}"
            r"\ifstrequal{#2}{link_cut_tree.hpp}{\phantomsection\label{listing:link-cut-tree}}{}}",
        )
        latex = latex.replace(r"\immediate\write18", r"\ShellEscape")
        if not yunlin:
            # Keep escaped underscores literal when matching running-header
            # marks against the personal listing names in header.tmp.
            latex = latex.replace(r"\marks\hdrmark{#1}", r"\marks\hdrmark{\detokenize{#1}}")
        latex = re.sub(r"(?m)^\\usepackage\[utf8\]\{inputenc\}[^\n]*\n", "", latex)
        latex = latex.replace(r"\lstset{inputencoding=utf8}" + "\n", "")
        style.write_text(latex)
        prepare_listings(content / "tex")
        shutil.copyfile(HERE / "cpp-reference.tex", stage / "cpp-reference.tex")
        driver = (HERE / "personal-kactl.tex").read_text()
        if yunlin:
            shutil.copyfile(HERE / "yunlin.tex", stage / "yunlin.tex")
            driver = "\\def\\YunlinEdition{1}\n" + driver
        (stage / "personal-kactl.tex").write_text(driver)
        local_bin = gnu_cpp_wrapper(stage, compiler)
        (stage / "build").mkdir()
        env = os.environ | {
            "PATH": f"{local_bin}{os.pathsep}{os.environ['PATH']}",
            "TEXINPUTS": ".:content/tex/:",
            "TEXMFCACHE": str(cache),
            "TEXMFVAR": str(cache),
            "max_print_line": "4096",
        }
        log = WORK / ("yunlin.log" if yunlin else "build.log")
        command = ["lualatex", "-shell-escape", "-interaction=nonstopmode",
                   "-halt-on-error", "-file-line-error", "-output-directory=build", "personal-kactl.tex"]
        toc = stage / "build" / "personal-kactl.toc"
        for _ in range(4 if yunlin else 2):
            old_toc = toc.read_bytes() if yunlin and toc.exists() else None
            (stage / "header.tmp").unlink(missing_ok=True)
            with log.open("w") as stream:
                result = subprocess.run(command, cwd=stage, env=env, stdout=stream, stderr=subprocess.STDOUT)
            if result.returncode:
                print("\n".join(log.read_text(errors="replace").splitlines()[-35:]))
                raise SystemExit(f"LuaLaTeX failed. See {log}")
            if yunlin and toc.read_bytes() == old_toc:
                break
        else:
            if yunlin:
                raise SystemExit(f"Yunlin table of contents did not stabilize. See {log}")
        if yunlin:
            summary = re.search(r"Output written on .*?\((\d+) pages?,", log.read_text())
            if not summary or int(summary[1]) > 25:
                raise SystemExit(f"Yunlin edition exceeds 25 pages or has no page count. See {log}")
            print(f"Yunlin edition: {summary[1]}/25 pages")
        output.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(dir=output.parent, delete=False) as target:
            temporary = Path(target.name)
            try:
                with (stage / "build" / "personal-kactl.pdf").open("rb") as pdf:
                    shutil.copyfileobj(pdf, target)
                target.close()
                temporary.replace(output)
            finally:
                temporary.unlink(missing_ok=True)
    print(output)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--gcc", default=os.environ.get("CC", "gcc"), help="GNU GCC command for listing hashes")
    parser.add_argument("--yunlin", action="store_true", help="Build the separate 25-page Yunlin notebook")
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    compiler = shutil.which(args.gcc)
    if compiler is None:
        parser.error(f"GNU GCC not found: {args.gcc}")
    test = subprocess.run(
        [compiler, "-E", "-x", "c++", "-fpreprocessed", "-"], input=b"int x;\n",
        stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
    )
    if test.returncode:
        parser.error("GNU GCC is required for KACTL hashes. On macOS pass --gcc gcc-<version>.")
    default = OUTPUT.with_name("yunlin-kactl.pdf") if args.yunlin else OUTPUT
    build(compiler, (args.output or default).resolve(), args.yunlin)


if __name__ == "__main__":
    main()
