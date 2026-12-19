#!/usr/bin/env python3
import os
import json
import re
import urllib.request
import urllib.error
import math
import hashlib
from functools import lru_cache
from html import escape
from pathlib import Path
from urllib.parse import quote, urlparse

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
DSA_DIR = os.path.join(REPO_ROOT, "Data Structures & Algorithms")
README_PATH = os.path.join(REPO_ROOT, "README.md")
METADATA_PATH = os.path.join(os.path.dirname(__file__), "problems_metadata.json")
OVERVIEW_PATH = Path(REPO_ROOT) / "assets" / "overview.svg"
PATTERN_CARDS = [
    ("hash-maps", "Hash maps", "Two Sum · Group Anagrams", "Data Structures & Algorithms/anagram-groups"),
    ("prefix-sums", "Prefix sums", "Subarray Sum Equals K", "Data Structures & Algorithms/subarray-sum-equals-k"),
    ("counting", "Counting", "Top K Frequent Elements", "Data Structures & Algorithms/top-k-elements-in-list"),
]


def asset_url(path):
    """Publish a distinct file for each image version, independent of URL queries."""
    content = path.read_bytes()
    version = hashlib.sha256(content).hexdigest()[:12]
    directory = path.parent / "readme"
    directory.mkdir(parents=True, exist_ok=True)
    versioned = directory / f"{path.stem}-{version}.svg"
    versioned.write_bytes(content)
    # Keep only the current generated version of this image in the working tree.
    for previous in directory.glob(f"{path.stem}-*.svg"):
        if previous != versioned and re.fullmatch(rf"{re.escape(path.stem)}-[0-9a-f]{{12}}\.svg", previous.name):
            previous.unlink()
    return f"assets/readme/{versioned.name}"


def write_pattern_cards():
    """Create one image per pattern so README links make whole cards clickable."""
    OVERVIEW_PATH.parent.mkdir(parents=True, exist_ok=True)
    links = []
    for slug, label, example, target in PATTERN_CARDS:
        asset_name = f"pattern-{slug}.svg"
        svg = f'''<svg xmlns="http://www.w3.org/2000/svg" width="288" height="84" viewBox="0 0 288 84" role="img" aria-labelledby="title desc">
<title id="title">{escape(label)}</title>
<desc id="desc">{escape(example)}. Open a {escape(label.lower())} solution.</desc>
<style>text {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; }}</style>
<rect x="1" y="1" width="286" height="82" rx="8" fill="#f5f8fa" stroke="#dce2e8"/>
<text x="16" y="31" fill="#566271" font-size="14">{escape(label)}</text>
<text x="16" y="57" fill="#172331" font-size="14" font-weight="700">{escape(example)}</text>
<path d="M258 30l11-11m-11 0h11v11" fill="none" stroke="#8b5bd5" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"/>
</svg>
'''
        asset_path = OVERVIEW_PATH.parent / asset_name
        asset_path.write_text(svg, encoding="utf-8")
        links.append(
            f'<a href="{quote(target)}"><img src="{asset_url(asset_path)}" '
            f'alt="{escape(label)}: {escape(example)} — open solution" width="32%"></a>'
        )
    return '<p align="center">' + "\n".join(links) + '</p>'


def write_overview(easy, medium, hard, pending=0):
    """Render the white Editorial design from the catalog counts."""
    total = easy + medium + hard + pending
    counts = [("Easy", easy, "#36b782"), ("Medium", medium, "#e5ae46"),
              ("Hard", hard, "#ef6b73")]
    largest = max(easy, medium, hard, 1)
    bars = []
    for index, (label, count, color) in enumerate(counts):
        y = 284 + index * 32
        width = 228 * count / largest
        bars.append(
            f'<text x="40" y="{y}" class="label">{label}</text>'
            f'<rect x="123" y="{y - 10}" width="228" height="8" rx="4" fill="#f5f8fa"/>'
            f'<rect x="123" y="{y - 10}" width="{width:.2f}" height="8" rx="4" fill="{color}"/>'
            f'<text x="391" y="{y}" class="count" text-anchor="end">{count}</text>'
        )

    segments = []
    circumference = 2 * math.pi * 76
    offset = 0
    for _, count, color in counts + [("Pending", pending, "#94a3b8")]:
        if count:
            length = circumference * count / total
            segments.append(
                f'<circle cx="708" cy="254" r="76" fill="none" stroke="{color}" '
                f'stroke-width="22" stroke-dasharray="{length:.4f} {circumference - length:.4f}" '
                f'stroke-dashoffset="{-offset:.4f}" transform="rotate(-90 708 254)"/>'
            )
            offset += length

    # On a tie, use the first category in the legend (Easy, Medium, Hard).
    leading_label, leading_count, _ = max(counts, key=lambda entry: entry[1])
    leading_share = round(100 * leading_count / total) if total else 0
    center_label = leading_label.lower()
    if not leading_count:
        center_label = "pending" if pending else "solved"
        leading_share = 100 if pending else 0
    pending_description = f" {pending} awaiting difficulty." if pending else ""
    pending_label = (f'<text x="40" y="371" class="ring-label">{pending} awaiting difficulty (gray)</text>'
                     if pending else "")
    svg = f'''<svg xmlns="http://www.w3.org/2000/svg" width="900" height="440" viewBox="0 0 900 440" role="img" aria-labelledby="title desc">
<title id="title">Baraa's coding journal — Problem Solving</title>
<desc id="desc">{total} problems solved: {easy} easy, {medium} medium, and {hard} hard.{pending_description}</desc>
<style>
text {{ font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; }}
.eyebrow {{ fill: #566271; font-size: 12px; font-weight: 600; letter-spacing: 1.4px; }}
.heading {{ fill: #172331; font-size: 34px; font-weight: 700; letter-spacing: -1.2px; }}
.total {{ fill: #172331; font-size: 76px; font-weight: 700; letter-spacing: -4px; }}
.subtitle {{ fill: #566271; font-size: 16px; }}
.label {{ fill: #172331; font-size: 14px; }}
.count {{ fill: #172331; font-size: 14px; font-weight: 700; }}
.percentage {{ fill: #172331; font-size: 36px; font-weight: 700; }}
.ring-label {{ fill: #566271; font-size: 14px; }}
.section {{ fill: #8b5bd5; font-size: 13px; font-weight: 700; letter-spacing: 1.2px; }}
</style>
<rect x="1" y="1" width="898" height="438" rx="14" fill="#ffffff" stroke="#dce2e8"/>
<rect x="40" y="36" width="4" height="86" fill="#8b5bd5"/>
<text x="62" y="50" class="eyebrow">BARAA'S CODING JOURNAL</text>
<text x="60" y="87" class="heading">Problem Solving</text>
<text x="62" y="114" class="subtitle">A curated archive of accepted C++ solutions.</text>
<text x="36" y="219" class="total">{total}</text>
<text x="40" y="247" class="subtitle">problems solved</text>
{''.join(bars)}{pending_label}
<circle cx="708" cy="254" r="76" fill="none" stroke="#f5f8fa" stroke-width="22"/>
{''.join(segments)}
<text x="708" y="256" class="percentage" text-anchor="middle">{leading_share}%</text>
<text x="708" y="281" class="ring-label" text-anchor="middle">{center_label}</text>
<line x1="40" y1="382" x2="860" y2="382" stroke="#dce2e8"/>
<text x="40" y="417" class="section">SELECTED PATTERNS</text>
</svg>
'''
    OVERVIEW_PATH.parent.mkdir(parents=True, exist_ok=True)
    OVERVIEW_PATH.write_text(svg, encoding="utf-8")

# Known NeetCode -> LeetCode slug mappings
NEETCODE_ALIASES = {
    "anagram-groups": "group-anagrams",
    "string-encode-and-decode": "encode-and-decode-strings",
    "search-2d-matrix": "search-a-2d-matrix",
    "products-of-array-discluding-self": "product-of-array-except-self",
    "eating-bananas": "koko-eating-bananas",
    "three-integer-sum": "3sum",
    "top-k-elements-in-list": "top-k-frequent-elements",
    "duplicate-integer": "contains-duplicate",
    "is-anagram": "valid-anagram",
    "two-integer-sum": "two-sum",
    "two-integer-sum-ii": "two-sum-ii-input-array-is-sorted",
    "is-palindrome": "valid-palindrome",
    "minimum-stack": "min-stack",
    "validate-parentheses": "valid-parentheses",
    "reverse-a-linked-list": "reverse-linked-list",
    "merge-two-sorted-linked-lists": "merge-two-sorted-lists",
    "reorder-linked-list": "reorder-list",
    "remove-node-from-end-of-linked-list": "remove-nth-node-from-end-of-list",
    "copy-linked-list-with-random-pointer": "copy-list-with-random-pointer",
    "find-duplicate-integer": "find-the-duplicate-number",
    "invert-a-binary-tree": "invert-binary-tree",
    "maximum-depth-of-binary-tree": "maximum-depth-of-binary-tree",
    "depth-of-binary-tree": "maximum-depth-of-binary-tree",
    "diameter-of-binary-tree": "diameter-of-binary-tree",
    "balanced-binary-tree": "balanced-binary-tree",
    "same-binary-tree": "same-tree",
    "subtree-of-a-binary-tree": "subtree-of-another-tree",
    "lowest-common-ancestor-in-binary-search-tree": "lowest-common-ancestor-of-a-binary-search-tree",
    "valid-binary-search-tree": "validate-binary-search-tree",
    "binary-tree-level-order-traversal": "binary-tree-level-order-traversal",
    "binary-tree-right-side-view": "binary-tree-right-side-view",
    "count-good-nodes-in-binary-tree": "count-good-nodes-in-binary-tree",
    "kth-smallest-element-in-a-bst": "kth-smallest-element-in-a-bst",
    "construct-binary-tree-from-preorder-and-inorder-traversal": "construct-binary-tree-from-preorder-and-inorder-traversal",
    "binary-tree-maximum-path-sum": "binary-tree-maximum-path-sum",
    "serialize-and-deserialize-binary-tree": "serialize-and-deserialize-binary-tree",
    "max-water-container": "container-with-most-water",
    "buy-and-sell-crypto": "best-time-to-buy-and-sell-stock",
    "find-target-in-rotated-sorted-array": "search-in-rotated-sorted-array",
    "longest-substring-without-duplicates": "longest-substring-without-repeating-characters",
    "linked-list-cycle-detection": "linked-list-cycle",
    "longest-repeating-substring-with-replacement": "longest-repeating-character-replacement",
    "permutation-string": "permutation-in-string",
    "combinations-of-a-phone-number": "letter-combinations-of-a-phone-number",
    "count-number-of-islands": "number-of-islands",
    "search-for-word": "word-search",

}

def load_metadata():
    if os.path.exists(METADATA_PATH):
        try:
            with open(METADATA_PATH, "r", encoding="utf-8") as f:
                return json.load(f)
        except Exception as e:
            print(f"Warning: Could not read metadata file: {e}")
    return {}

def save_metadata(meta):
    try:
        with open(METADATA_PATH, "w", encoding="utf-8") as f:
            json.dump(meta, f, indent=2, ensure_ascii=False)
            f.write("\n")
    except Exception as e:
        print(f"Warning: Could not save metadata file: {e}")

def valid_difficulty(value):
    value = value.strip().capitalize() if isinstance(value, str) else None
    return value if value in {"Easy", "Medium", "Hard"} else None


def fetch_leetcode_info(slug):
    leetcode_slug = NEETCODE_ALIASES.get(slug, slug)
    query = """
    query getQuestionDetail($titleSlug: String!) {
      question(titleSlug: $titleSlug) {
        title
        difficulty
        topicTags {
          name
        }
      }
    }
    """
    url = "https://leetcode.com/graphql"
    data = json.dumps({"query": query, "variables": {"titleSlug": leetcode_slug}}).encode("utf-8")
    req = urllib.request.Request(
        url,
        data=data,
        headers={
            "Content-Type": "application/json",
            "User-Agent": "Mozilla/5.0 (GitHubAction-ProblemTracer)"
        }
    )
    try:
        with urllib.request.urlopen(req, timeout=5) as response:
            payload = json.loads(response.read().decode("utf-8"))
            q = (payload.get("data") or {}).get("question")
            if q:
                title = q.get("title")
                diff = valid_difficulty(q.get("difficulty"))
                if not title or not diff:
                    return None
                tags = [t["name"] for t in q.get("topicTags", [])[:2]]
                cat = " / ".join(tags) if tags else "Algorithms"
                return {"title": title, "difficulty": diff, "category": cat,
                        "source": f"https://leetcode.com/problems/{leetcode_slug}/"}
    except Exception as e:
        print(f"Notice: Could not fetch info from LeetCode for {slug}: {e}")
    return None


NEETCODE_CATALOG_URL = "https://raw.githubusercontent.com/neetcode-gh/leetcode/main/.problemSiteData.json"


@lru_cache(maxsize=1)
def load_neetcode_catalog():
    """Fetch once per run, including when multiple lookups need the fallback."""
    try:
        with urllib.request.urlopen(NEETCODE_CATALOG_URL, timeout=10) as response:
            rows = json.load(response)
        if not isinstance(rows, list):
            return {}
        return {row["link"].strip("/"): row for row in rows
                if isinstance(row, dict) and isinstance(row.get("link"), str)}
    except Exception as e:
        print(f"Notice: Could not fetch NeetCode catalog: {e}")
        return {}


def fetch_problem_info(slug):
    meta = fetch_leetcode_info(slug)
    if meta:
        return meta
    canonical_slug = NEETCODE_ALIASES.get(slug, slug)
    row = load_neetcode_catalog().get(canonical_slug, {})
    difficulty = valid_difficulty(row.get("difficulty"))
    if difficulty and row.get("problem"):
        return {"title": row["problem"], "difficulty": difficulty,
                "category": row.get("pattern") or "Algorithms",
                "source": NEETCODE_CATALOG_URL}
    return None


def resolve_metadata(item, metadata):
    """Cache known difficulties only; unresolved entries are retried next run."""
    slug = item["slug"]
    cached = metadata.get(slug) or {}
    readme_diff = valid_difficulty(item.get("readme_diff"))
    if readme_diff:
        resolved = {**cached,
                    "title": item.get("readme_title") or cached.get("title") or slug_to_title(slug),
                    "difficulty": readme_diff,
                    "category": cached.get("category") or "Algorithms",
                    "source": f'{item["folder_relpath"]}/README.md'}
    else:
        # The old fallback stored fabricated Easy entries with this signature.
        legacy_fallback = not cached.get("source") and cached.get("category") == "Algorithms"
        difficulty = valid_difficulty(cached.get("difficulty"))
        if difficulty and not legacy_fallback:
            return {**cached, "difficulty": difficulty}
        resolved = fetch_problem_info(slug)

    if resolved:
        metadata[slug] = resolved
        return resolved

    # Remove stale guesses, rather than allowing a failed refresh to preserve them.
    metadata.pop(slug, None)
    print(f"::warning::Difficulty pending for {slug}; it will be retried on the next update.")
    return {"title": item.get("readme_title") or cached.get("title") or slug_to_title(slug),
            "difficulty": "Pending", "category": cached.get("category") or "Algorithms"}

def slug_to_title(slug):
    parts = slug.split("-")
    roman_numerals = {"i": "I", "ii": "II", "iii": "III", "iv": "IV", "v": "V"}
    return " ".join([roman_numerals.get(p.lower(), p.capitalize()) for p in parts])

def find_dsa_solution_file(prob_dir):
    if not os.path.exists(prob_dir):
        return None
    files = sorted([f for f in os.listdir(prob_dir) if f.startswith("submission-") and not f.startswith(".")])
    if files:
        return files[-1]  # latest submission
    code_files = sorted([f for f in os.listdir(prob_dir) if f.endswith((".cpp", ".py", ".java", ".ts", ".js", ".cs", ".go", ".rs"))])
    if code_files:
        return code_files[0]
    return None

def find_all_problems():
    problems = []

    # 1. Scan Data Structures & Algorithms
    if os.path.exists(DSA_DIR):
        for d in sorted(os.listdir(DSA_DIR)):
            prob_dir = os.path.join(DSA_DIR, d)
            if os.path.isdir(prob_dir) and not d.startswith("."):
                sol_file = find_dsa_solution_file(prob_dir)
                rel_folder = f"Data Structures & Algorithms/{d}"
                rel_sol = f"{rel_folder}/{sol_file}" if sol_file else None
                problems.append({
                    "slug": d,
                    "folder_relpath": rel_folder,
                    "sol_relpath": rel_sol,
                    "source": "DSA"
                })

    # 2. Scan LeetBridge / Root problem folders (e.g. 0001-two-sum)
    for d in sorted(os.listdir(REPO_ROOT)):
        prob_dir = os.path.join(REPO_ROOT, d)
        if not os.path.isdir(prob_dir) or d.startswith("."):
            continue
        if d in ["Data Structures & Algorithms"]:
            continue

        is_leetbridge = bool(re.match(r"^\d{4}-", d))
        readme_path = os.path.join(prob_dir, "README.md")
        has_readme = os.path.exists(readme_path)

        if is_leetbridge or (has_readme and any(f.startswith("solution.") for f in os.listdir(prob_dir))):
            slug = re.sub(r"^\d+-", "", d)
            sol_files = sorted([f for f in os.listdir(prob_dir) if f.startswith("solution.")])
            sol_file = sol_files[0] if sol_files else None
            rel_sol = f"{d}/{sol_file}" if sol_file else None

            readme_title = None
            readme_diff = None
            if has_readme:
                try:
                    with open(readme_path, "r", encoding="utf-8") as rf:
                        txt = rf.read()
                        m_title = re.search(r"^#\s+(?:\d+\.\s*)?([^\n\r]+)", txt, re.MULTILINE)
                        if m_title:
                            readme_title = m_title.group(1).strip()
                        m_diff = re.search(r"\*\*Difficulty:\*\*\s*([A-Za-z]+)", txt)
                        if m_diff:
                            readme_diff = m_diff.group(1).strip()
                except Exception:
                    pass

            problems.append({
                "slug": slug,
                "folder_relpath": d,
                "sol_relpath": rel_sol,
                "readme_title": readme_title,
                "readme_diff": readme_diff,
                "source": "LeetCode"
            })

    return problems

def canonical_problem_slug(slug, meta):
    source = urlparse(meta.get("source") or "")
    match = re.match(r"^/problems/([^/]+)", source.path)
    if source.hostname in {"leetcode.com", "www.leetcode.com"} and match:
        slug = match.group(1)
    return NEETCODE_ALIASES.get(slug, slug)


def main():
    metadata = load_metadata()
    original_metadata = json.dumps(metadata, sort_keys=True)
    load_neetcode_catalog.cache_clear()

    problems = find_all_problems()
    print(f"Total problems discovered across repository: {len(problems)}")

    problems_by_diff = {"Easy": [], "Medium": [], "Hard": [], "Pending": []}
    unique_problems = {}

    for item in problems:
        slug = item["slug"]
        meta = resolve_metadata(item, metadata)
        diff = meta["difficulty"]
        title = item.get("readme_title") or meta.get("title", slug_to_title(slug))
        entry = {
            "difficulty": diff,
            "title": title,
            "category": meta.get("category", "Algorithms"),
            "folder_relpath": item["folder_relpath"],
            "sol_relpath": item["sol_relpath"]
        }
        # Prefer verified difficulty and a solution link. On ties, keep the
        # first entry; the hand-organized folders are scanned before sync folders.
        priority = (diff != "Pending", bool(item["sol_relpath"]))
        key = canonical_problem_slug(slug, meta)
        if key not in unique_problems or priority > unique_problems[key][0]:
            unique_problems[key] = (priority, entry)

    for _, entry in unique_problems.values():
        problems_by_diff[entry["difficulty"]].append(entry)

    if json.dumps(metadata, sort_keys=True) != original_metadata:
        save_metadata(metadata)

    # Sort each list alphabetically by problem title
    for diff in problems_by_diff:
        problems_by_diff[diff].sort(key=lambda x: x["title"].lower())

    easy_count = len(problems_by_diff.get("Easy", []))
    medium_count = len(problems_by_diff.get("Medium", []))
    hard_count = len(problems_by_diff.get("Hard", []))
    pending_count = len(problems_by_diff["Pending"])
    total_count = easy_count + medium_count + hard_count + pending_count
    write_overview(easy_count, medium_count, hard_count, pending_count)
    pending_description = f" {pending_count} awaiting difficulty." if pending_count else ""
    pattern_cards = write_pattern_cards()

    # Own the entire README so older LeetBridge panels cannot survive a refresh.
    lines = [
        "<!-- Generated by .github/scripts/update_readme.py. Edit the generator to change this README. -->",
        "",
        f'<p align="center"><img src="{asset_url(OVERVIEW_PATH)}" alt="Baraa\'s coding journal: {total_count} problems solved — {easy_count} Easy, {medium_count} Medium, {hard_count} Hard.{pending_description}" width="100%"></p>',
        "",
        pattern_cards,
        "",
        '<p align="center"><a href="https://leetcode.com/u/bali19/">LeetCode profile ↗</a></p>',
        "",
        '<details id="solution-archive">',
        f"<summary><strong>Browse all {total_count} solutions</strong></summary>",
        "",
        "## Solution catalog",
        "",
        "LeetCode and NeetCode solutions, organized by difficulty and problem pattern.",
        ""
    ]

    def render_table(diff_label, emoji, problem_items):
        table_lines = [
            "---",
            "",
            f'<a id="{diff_label.lower().replace(" ", "-")}"></a>',
            "",
            f"### {emoji} {diff_label} ({len(problem_items)} Problems)",
            "",
            "| # | Problem | Category / Pattern | Solution |",
            "| :-: | :--- | :--- | :-: |"
        ]
        for idx, it in enumerate(problem_items, 1):
            prob_link = f"[{it['title']}](<{it['folder_relpath']}>)"
            if it["sol_relpath"]:
                ext = os.path.splitext(it["sol_relpath"])[1]
                lang = "C++" if ext == ".cpp" else "Python" if ext == ".py" else "Code"
                sol_link = f"[{lang}](<{it['sol_relpath']}>)"
            else:
                sol_link = f"[Folder](<{it['folder_relpath']}>)"
            table_lines.append(f"| {idx} | {prob_link} | {it['category']} | {sol_link} |")
        table_lines.append("")
        return table_lines

    lines.extend(render_table("Easy", "🟢", problems_by_diff.get("Easy", [])))
    lines.extend(render_table("Medium", "🟡", problems_by_diff.get("Medium", [])))
    if hard_count > 0:
        lines.extend(render_table("Hard", "🔴", problems_by_diff.get("Hard", [])))
    if pending_count:
        lines.extend(render_table("Difficulty pending", "⚪", problems_by_diff["Pending"]))
        lines.extend(["Difficulty could not be verified yet. These solutions count toward the total and are checked again on each automatic update.", ""])

    lines.extend(["</details>", ""])
    final_content = "\n".join(lines)

    with open(README_PATH, "w", encoding="utf-8") as f:
        f.write(final_content)

    print("README.md successfully updated!")

if __name__ == "__main__":
    main()
