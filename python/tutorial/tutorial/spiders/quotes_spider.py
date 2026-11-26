from pathlib import Path

import scrapy


class QuotesSpider(scrapy.Spider):
    name = "quotes"

    start_urls = [
        "https://quotes.toscrape.com/page/1/",
        "https://quotes.toscrape.com/page/2/",
    ]

    def parse(self, response):
        for quotes in response.css("div.quote"):
            yield {
                "text": quotes.css("span.text::text"),
                "author": quotes.css("small.author::text"),
                "tags": quotes.css("a.tag").getall(),
            }

        # Path(filename).write_bytes(.body)
