"""Write the static snapshot that stock-portfolio.html shows until the live API answers.

Run from anywhere: python export_snapshot.py
"""

import json
import os
import tempfile
from datetime import datetime, UTC

import app
from data_collector import STOCKS, collect_all_data, create_connection

OUTPUT = os.path.join(app.BASE_DIR, "..", "stock-snapshot.json")


def main():
    with tempfile.TemporaryDirectory() as folder:
        app.DB_PATH = os.path.join(folder, "snapshot.db")
        collect_all_data(db_path=app.DB_PATH, period="6mo")

        # Today's bar is still changing while the market is open, so leave it out
        conn = create_connection(app.DB_PATH)
        conn.execute("DELETE FROM stock_prices WHERE date >= ?", (datetime.now(UTC).date().isoformat(),))
        conn.commit()
        conn.close()

        series = app._query_timeseries(STOCKS)
        summary = app._query_summary(STOCKS)

    if len(series) != len(STOCKS):
        raise SystemExit("Some symbols returned no data, so the old snapshot was kept.")

    snapshot = {
        "as_of": max(row["dates"][-1] for row in series),
        "symbols": STOCKS,
        "series": series,
        "summary": summary,
    }
    with open(OUTPUT, "w", encoding="utf-8") as f:
        json.dump(snapshot, f, separators=(",", ":"))
    print(f"Wrote {os.path.normpath(OUTPUT)} (data to {snapshot['as_of']})")


if __name__ == "__main__":
    main()
