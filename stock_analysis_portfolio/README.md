# Stock analytics dashboard

Daily prices for AAPL, MSFT, GOOGL, AMZN and META. An ETL job pulls them from yfinance into SQLite, a Flask API serves them, and Chart.js draws them.

[Live page](https://1brah1.github.io/cs_stuff/stock-portfolio.html)

```text
yfinance  -->  data_collector.py  -->  SQLite  -->  app.py (Flask)  -->  Chart.js page
```

- **Incremental ETL:** a new database loads six months of prices once. After that, each run fetches only recent days and upserts them on `(symbol, date)`, so running it again never creates duplicates.
- **Works while the API sleeps:** the API is on a free server that shuts down when idle. The public page shows a saved snapshot first and switches to live data when the API answers.

## Run it

```bash
pip install -r requirements.txt
python run_dashboard.py
```

Then open http://localhost:5000. To save the charts as PNG files instead, run `python main.py`.

## API

| Endpoint | Returns |
| --- | --- |
| `GET /api/timeseries?symbols=AAPL,MSFT` | Prices, volume, daily change and normalized price for each symbol |
| `GET /api/summary` | Latest close, price range and average volume |
| `GET /api/health` | Row count, last update and last ETL error |
| `POST /api/refresh` | Starts an ETL run |

## Settings

| Variable | Default | Meaning |
| --- | --- | --- |
| `STOCK_REFRESH_SECONDS` | `300` | Time between ETL runs |
| `STOCK_BACKFILL_PERIOD` | `6mo` | How much history an empty database loads |
| `STOCK_FETCH_PERIOD` | `5d` | How far back later runs look |
| `STOCK_FETCH_INTERVAL` | `1d` | Bar size |
| `CORS_ORIGINS` | `*` | Sites allowed to call the API, separated by commas |

To track other stocks, edit `STOCKS` in `data_collector.py`.

## Deploy

[`render.yaml`](../render.yaml) sets up the API on Render, which deploys from the `gh-pages` branch. The page itself is [`stock-portfolio.html`](../stock-portfolio.html), served by GitHub Pages from the same branch.

To update the saved prices, run `python export_snapshot.py`. It writes `stock-snapshot.json` next to the page.

## Files

| File | Purpose |
| --- | --- |
| `data_collector.py`, `schema.sql` | ETL and database schema |
| `app.py`, `wsgi.py`, `run_dashboard.py` | API, and how to start it in production or locally |
| `templates/`, `static/` | Dashboard served by Flask |
| `export_snapshot.py` | Writes the saved prices for the public page |
| `main.py`, `visualize.py` | ETL plus PNG charts |

yfinance data can be delayed. This is a learning project, not financial advice.
