# Start the tests via `make test-debug` or `make test-release`

TEXT = 'Hello, world!'


async def test_create_and_retrieve(service_client):
    response = await service_client.post(
        '/store', params={'author': 'TestAuthor'}, data=TEXT,
    )
    assert response.status == 200

    json_response = response.json()
    assert list(json_response) == ['uuid']
    uuid = json_response['uuid']

    response = await service_client.get(f'/retrieve/{uuid}')
    assert response.status == 200
    assert response.text == TEXT


async def test_latest(service_client):
    response = await service_client.post(
        '/store', params={'author': 'TestAuthor'}, data=TEXT,
    )
    assert response.status == 200

    response = await service_client.get('/latest')
    assert response.status == 200
    json_response = response.json()
    assert 'items' in json_response
    assert len(json_response['items']) > 0
    
    found = False
    for item in json_response['items']:
        if item['text'].startswith(TEXT[:10]):
            found = True
            break
    assert found


async def test_retrieve_not_found(service_client):
    response = await service_client.get('/retrieve/00000000-0000-0000-0000-000000000000')
    assert response.status == 404


async def test_store_missing_author(service_client):
    response = await service_client.post(
        '/store', data=TEXT,
    )
    assert response.status == 400
    assert 'author' in response.text.lower()


async def test_store_empty_body(service_client):
    response = await service_client.post(
        '/store', params={'author': 'TestAuthor'}, data='',
    )
    assert response.status == 400


async def test_retrieve_invalid_uuid(service_client):
    response = await service_client.get('/retrieve/not-a-uuid')
    assert response.status == 400


async def test_multiple_authors(service_client):
    authors = ['Alice', 'Bob', 'Charlie']
    uuids = []
    
    for author in authors:
        response = await service_client.post(
            '/store',
            params={'author': author},
            data=f'Paste from {author}',
        )
        assert response.status == 200
        uuids.append(response.json()['uuid'])
    
    for i, author in enumerate(authors):
        response = await service_client.get(f'/retrieve/{uuids[i]}')
        assert response.status == 200
        assert f'Paste from {author}' in response.text
