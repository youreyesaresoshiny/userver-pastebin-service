DROP SCHEMA IF EXISTS upastebin CASCADE;
DROP SCHEMA IF EXISTS hello_schema CASCADE;

CREATE SCHEMA IF NOT EXISTS upastebin;
CREATE SCHEMA IF NOT EXISTS hello_schema;

CREATE TABLE IF NOT EXISTS upastebin.texts (
    uuid UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    author TEXT NOT NULL,
    ip_source TEXT NOT NULL,
    text TEXT NOT NULL CHECK (octet_length(text) <= 1073741824),
    created_at TIMESTAMPTZ NOT NULL DEFAULT NOW()
);

CREATE INDEX IF NOT EXISTS idx_texts_created_at 
    ON upastebin.texts(created_at DESC);

CREATE INDEX IF NOT EXISTS idx_texts_author 
    ON upastebin.texts(author);

CREATE TABLE IF NOT EXISTS hello_schema.users (
    name TEXT PRIMARY KEY,
    count INTEGER NOT NULL DEFAULT 1
);
