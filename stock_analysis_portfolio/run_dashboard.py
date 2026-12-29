#!/usr/bin/env python
"""Convenience entrypoint for the live stock dashboard."""

from app import app, start_background_jobs


if __name__ == "__main__":
    start_background_jobs()
    app.run(host="0.0.0.0", port=5000, debug=False)
