# Local setup

You need Python 3.12, Node.js 18 or newer, and an [OpenRouter](https://openrouter.ai/) API key. The database is a SQLite file that the backend creates for you.

## Backend

```bash
cd backend
python -m venv venv
source venv/bin/activate      # Windows: venv\Scripts\activate
pip install -r requirements.txt
mkdir -p data
python setup_env.py           # asks for your API key and writes .env
python run.py
```

The API runs on http://localhost:8000, with interactive docs at http://localhost:8000/docs.

## Frontend

```bash
cd frontend
npm install
echo "REACT_APP_API_URL=http://localhost:8000" > .env
npm start
```

The app runs on http://localhost:3000.

## Tests

```bash
cd backend
pip install pytest
python -m pytest tests
```

Never commit `.env` or API keys. If something doesn't work, see [TROUBLESHOOTING.md](./TROUBLESHOOTING.md).
