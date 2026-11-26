import os
import re
import scrapy
from markdownify import markdownify as md


class LearnCpp(scrapy.Spider):
    name = "learncpp"
    start_urls = ["https://learncpp.com"]
    output_dir = "learncpp_lessons"

    def parse(self, response):
        os.makedirs(self.output_dir, exist_ok=True)

        for row in response.css("div.lessontable-row"):
            lesson_num = (
                row.css("div.lessontable-row-number::text").get(default="").strip()
            )

            # Grab the first matching <a> tag (a single Selector, not a SelectorList)
            link = row.css("div.lessontable-row-title a")
            if not link:
                continue

            href = link.attrib.get("href")
            if not href:
                continue

            lesson_title = link.css("::text").get(default="Untitled").strip()

            # Build the filename: 0.1_Introduction to these tutorials.md
            raw_name = f"{lesson_num}_{lesson_title}" if lesson_num else lesson_title
            safe_name = re.sub(r'[\\/*?:"<>|]', "", raw_name).strip()
            filename = f"{safe_name}.md"

            # Pass the href string instead of the SelectorList
            yield response.follow(
                href,
                callback=self.parse_text,
                cb_kwargs={
                    "filename": filename,
                    "full_title": f"{lesson_num} — {lesson_title}"
                    if lesson_num
                    else lesson_title,
                },
            )

    def parse_text(self, response, filename, full_title):
        # Remove the bottom navigation table ("Next lesson" / "Previous lesson") before converting
        content_selector = response.css("div.entry-content")
        if not content_selector:
            return

        # Filter out the navigation div inside entry-content
        clean_html_parts = [
            node.get()
            for node in content_selector.xpath(
                "./node()[not(contains(@class, 'prevnext'))]"
            )
        ]
        content_html = "".join(clean_html_parts)

        # Convert HTML to Markdown with C++ syntax highlighting
        markdown_body = md(
            content_html,
            heading_style="ATX",
            code_language="cpp",
            strip=["script", "style"],
        )

        # Clean trailing whitespace on each line
        clean_markdown = "\n".join(line.rstrip() for line in markdown_body.splitlines())

        filepath = os.path.join(self.output_dir, filename)
        with open(filepath, "w", encoding="utf-8") as f:
            f.write(f"# {full_title}\n\n")
            f.write(f"**Source:** {response.url}\n\n")
            f.write(clean_markdown.strip() + "\n")
