# cs_stuff

Earlier projects of mine, from web apps to embedded and C++. Newer work is on my [portfolio](https://1brah1.github.io/).

| Project | What it is | Built with | Links |
| --- | --- | --- | --- |
| **AI Document Reviewer** | Upload a `.txt` or `.pdf` and get written feedback from an LLM. Each visitor's files stay in their own session and expire after an hour. | FastAPI, React, TypeScript, SQLite | [Live app](https://1brah1.github.io/cs_stuff/ai-reviewer/) · [Code](AI-solver-reviewer/) |
| **Stock analytics dashboard** | An ETL job pulls daily prices from yfinance into SQLite, and a Flask API feeds the charts. | Python, Flask, SQLite, Chart.js | [Live page](https://1brah1.github.io/cs_stuff/stock-portfolio.html) · [Code](stock_analysis_portfolio/) |
| **Bluetooth robot car** | A two-motor car driven from a phone over Bluetooth, using a small text protocol. | Arduino C++, L298N, React Native | [Overview](https://1brah1.github.io/cs_stuff/bluetooth_robot_car/website/index.html) · [Code](bluetooth_robot_car/) |
| **C++ hash table** | A templated hash table that grows by linking a larger table instead of rehashing, used to index a small in-memory database. | C++11, Make | [Code](hashtable_implementation/) |

There's also an [LED flasher board](KiCad_electronic_schematics/LED_Flasher/) made in KiCad.

Both live apps use Render's free tier, so the first request can take a minute while the server wakes up. The stock page shows saved prices until then.

![Stock analytics dashboard showing normalized prices for five tech stocks](docs/stock-dashboard.png)

## Run something locally

Each project folder has its own README. The quickest one to try is the hash table, which only needs `g++` and `make`:

```bash
cd hashtable_implementation
make test
```

## Branches

- `main` has the source code.
- `gh-pages` is the published site. The stock API is also deployed from there.

## License

The AI Document Reviewer is under the [MIT License](AI-solver-reviewer/LICENSE).
