# Generate the PNG charts

```bash
cd stock_analysis_portfolio
pip install -r requirements.txt
python main.py
```

This writes six charts to `visualizations/`:

- `price_trends.png`: price and high/low range for each stock
- `volume_analysis.png`: trading volume
- `price_comparison.png`: all stocks, starting at 100
- `daily_changes.png`: daily change in percent
- `price_range.png`: high/low range with the closing price
- `summary_stats.png`: current prices, ranges and volumes

On Windows with Miniconda, `generate_and_commit.bat` activates the base environment and runs the same script. It doesn't commit anything, only prints the Git commands to use.
