# Troubleshooting

| Problem | What to do |
| --- | --- |
| `No module named 'fastapi'` | Activate the virtual environment, then run `pip install -r requirements.txt` in `backend/`. |
| `pydantic-core` fails to build | Use Python 3.12. The pinned versions don't have builds for newer Python versions. |
| `unable to open database file` | Create the folder with `mkdir -p data` in `backend/`. |
| Port 8000 is already in use | Change the port in `backend/run.py`, and update `REACT_APP_API_URL` to match. |
| The frontend can't reach the API | Check that the API is running and that `frontend/.env` has the right `REACT_APP_API_URL`. Restart `npm start` after changing it. |
| Upload works but the review fails | Check `OPENROUTER_API_KEY` in `backend/.env`, or on Render for the live app. |
| `Session ID required` | Send an `X-Session-Id` header. The frontend does this for you. |
| The live app is slow at first | The free server sleeps when idle and can take a minute to wake up. |
