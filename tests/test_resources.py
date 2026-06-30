# Start the tests via `make test-debug` or `make test-release`

async def test_resources_path_traversal_protection(service_client):
    response = await service_client.get('/r/../etc/passwd')
    assert response.status == 400
    
    response = await service_client.get('/r/..%2Fetc%2Fpasswd')
    assert response.status in (400, 404)
    
    response = await service_client.get('/r//etc/passwd')
    assert response.status in (400, 404)


async def test_resources_missing_file(service_client):
    response = await service_client.get('/r/nonexistent_file.txt')
    assert response.status == 404
