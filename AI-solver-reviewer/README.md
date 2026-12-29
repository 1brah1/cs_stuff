# AI Document Reviewer

Upload a `.txt` or `.pdf` file and get written feedback on its content, grammar and structure from DeepSeek, called through OpenRouter.

[Live app](https://1brah1.github.io/cs_stuff/ai-reviewer/) · [API docs](https://cs-stuff-1.onrender.com/docs)

The API runs on Render's free tier, which sleeps when idle. The first request can take a minute.

## How it works

```text
React app (GitHub Pages)  -->  FastAPI (Render)  -->  OpenRouter (DeepSeek)
                                     |
                                  SQLite
```

1. The browser creates a random session ID and sends it with every request.
2. The API extracts the text from the file and stores it under that session.
3. The text goes to the model, and the review is saved with the document.
4. Documents and reviews expire after an hour. A background job deletes them every 15 minutes.

A document can only be read with the session ID that uploaded it. The tests in [`backend/tests`](backend/tests) check this.

**Built with:** FastAPI, SQLAlchemy, SQLite, APScheduler, React 18 and TypeScript. An earlier version ran on AWS EC2 with Docker.

## Run it locally

You need Python 3.12, Node.js 18 or newer, and an [OpenRouter](https://openrouter.ai/) API key.

```bash
cd backend
pip install -r requirements.txt
mkdir -p data
python setup_env.py     # asks for your API key and writes .env
python run.py           # http://localhost:8000
```

In a second terminal:

```bash
cd frontend
npm install
echo "REACT_APP_API_URL=http://localhost:8000" > .env
npm start               # http://localhost:3000
```

## API

All paths start with `/api/v1`. Document and review requests need an `X-Session-Id` header.

| Endpoint | Purpose |
| --- | --- |
| `POST /auth/login` | Demo token (`demo_user` / `demo`) |
| `POST /documents/upload` | Upload a file |
| `GET /documents/` | List this session's documents |
| `GET /documents/{id}` | Get one document |
| `POST /reviews/{document_id}` | Generate a review |
| `GET /reviews/{document_id}` | List a document's reviews |
| `GET /reviews/` | List this session's reviews |
| `POST /chat` | Ask a question about the uploaded documents |

The login is only a demo. The session ID is what separates visitors, so don't upload anything sensitive.

## Settings

| Variable | Used by | Meaning |
| --- | --- | --- |
| `OPENROUTER_API_KEY` | Backend | Needed for reviews and chat |
| `DATABASE_URL` | Backend | Defaults to `sqlite:///./data/ai_reviewer.db` |
| `REACT_APP_API_URL` | Frontend | Address of the API, set when building |

## Folders

- `backend/`: the API and its tests
- `frontend/`: the React app
- `frontend-simple/`: the first version, in plain JavaScript

More: [setup](SETUP.md), [deployment](DEPLOYMENT.md), [troubleshooting](TROUBLESHOOTING.md), [contributing](CONTRIBUTING.md). Licensed under [MIT](LICENSE).
