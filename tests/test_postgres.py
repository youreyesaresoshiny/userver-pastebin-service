# Start the tests via `make test-debug` or `make test-release`

import pytest

from testsuite.databases import pgsql  # noqa: F401


async def test_store_and_retrieve(service_client):
    TEXT = 'Test paste from postgres'
    
    response = await service_client.post(
        '/store',
        params={'author': 'db-test-user'},
        data=TEXT,
    )
    assert response.status == 200

    json_response = response.json()
    uuid = json_response['uuid']

    response = await service_client.get(f'/retrieve/{uuid}')
    assert response.status == 200
    assert response.text == TEXT


async def test_multiple_pastes(service_client):
    pastes = [
        ('user1', 'First paste'),
        ('user2', 'Second paste'),
        ('user3', 'Third paste'),
    ]
    
    uuids = []
    for author, text in pastes:
        response = await service_client.post(
            '/store',
            params={'author': author},
            data=text,
        )
        assert response.status == 200
        uuids.append(response.json()['uuid'])
    
    for author, text in pastes:
        response = await service_client.get(f'/retrieve/{uuids[pastes.index((author, text))]}')
        assert response.status == 200
        assert response.text == text


async def test_latest_returns_newest_first(service_client):
    import time
    
    pastes = [
        ('user_first', 'First paste'),
        ('user_second', 'Second paste'),
        ('user_third', 'Third paste'),
    ]
    
    for author, text in pastes:
        response = await service_client.post(
            '/store',
            params={'author': author},
            data=text,
        )
        assert response.status == 200
        time.sleep(0.01)
    
    response = await service_client.get('/latest')
    assert response.status == 200
    items = response.json()['items']
    
    assert items[0]['author'] == 'user_third'
    assert items[1]['author'] == 'user_second'
    assert items[2]['author'] == 'user_first'
