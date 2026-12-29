"""One visitor must not be able to read another visitor's documents."""

OWNER = {"X-Session-Id": "session-owner"}
OTHER = {"X-Session-Id": "session-other"}


def upload(client, content=b"private notes", headers=OWNER):
    return client.post(
        "/api/v1/documents/upload",
        files={"file": ("notes.txt", content, "text/plain")},
        headers=headers,
    )


def test_owner_can_read_document_and_reviews(client):
    document_id = upload(client).json()["id"]

    response = client.get(f"/api/v1/documents/{document_id}", headers=OWNER)
    assert response.status_code == 200
    assert response.json()["content"] == "private notes"
    assert client.get(f"/api/v1/reviews/{document_id}", headers=OWNER).json() == []


def test_other_session_cannot_read_document_or_reviews(client):
    document_id = upload(client).json()["id"]

    assert client.get(f"/api/v1/documents/{document_id}", headers=OTHER).status_code == 404
    assert client.get(f"/api/v1/reviews/{document_id}", headers=OTHER).status_code == 404


def test_session_header_is_required(client):
    document_id = upload(client).json()["id"]

    assert client.get(f"/api/v1/documents/{document_id}").status_code == 400
    assert client.get(f"/api/v1/reviews/{document_id}").status_code == 400


def test_non_utf8_text_file_is_accepted(client):
    assert upload(client, content="café".encode("latin-1")).status_code == 200


def test_unsupported_file_type_is_rejected(client):
    response = client.post(
        "/api/v1/documents/upload",
        files={"file": ("photo.png", b"x", "image/png")},
        headers=OWNER,
    )
    assert response.status_code == 400
