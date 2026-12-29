# Simple frontend

The first version of the interface: plain HTML, CSS and JavaScript with a chat view. The [React frontend](../frontend/) has replaced it, and this one is kept for reference.

To run it, start the backend, then:

```bash
cd AI-solver-reviewer/frontend-simple
python -m http.server 3000
```

Open http://localhost:3000. It uses the API on `localhost:8000`, or the hosted one if you open it from another address.

It uses these endpoints:

- `POST /api/v1/documents/upload`
- `POST /api/v1/chat`
- `POST /api/v1/session/{session_id}/cleanup`, called when the page closes
