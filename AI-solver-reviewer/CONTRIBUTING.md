# Contributing to AI Document Reviewer

How to set up the project, run the tests and send a change.

## Development Setup

1. Fork the repository
2. Clone your fork: `git clone https://github.com/<your-username>/cs_stuff.git`
3. Open `AI-solver-reviewer/` and follow the setup instructions in [SETUP.md](./SETUP.md)
4. Create a new branch: `git checkout -b feature/your-feature-name`

## Code Style

### Backend (Python)
- Follow PEP 8 style guide
- Use type hints where possible
- Maximum line length: 120 characters
- Use black or flake8 for formatting (optional)

### Frontend (TypeScript/React)
- Use TypeScript for all new code
- Follow React best practices
- Use functional components with hooks
- Use meaningful variable and function names

## Testing

### Backend Tests
```bash
cd backend
pip install pytest
python -m pytest tests
```

### Frontend Checks
```bash
cd frontend
npx tsc --noEmit
npm run build
```

## Pull Request Process

1. Ensure all tests pass
2. Update documentation if needed
3. Write clear commit messages
4. Create a pull request with:
   - Clear description of changes
   - Reference to any related issues
   - Screenshots (for UI changes)

## Commit Messages

Use clear, descriptive commit messages:
- `feat: Add new feature`
- `fix: Fix bug in document upload`
- `docs: Update README`
- `refactor: Refactor API endpoints`

## Questions?

Open an issue for questions or discussions about contributions.
