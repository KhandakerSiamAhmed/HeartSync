-- ==============================================================================
-- HeartSync: Supabase Database Schema
-- ==============================================================================

-- 1. Create the 'messages' table
CREATE TABLE messages (
    id UUID PRIMARY KEY DEFAULT uuid_generate_v4(),
    created_at TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now()) NOT NULL,
    sender_name TEXT NOT NULL CHECK (char_length(sender_name) <= 14),
    message_body TEXT,
    image_path TEXT, -- The path inside the 'heartsync_assets' storage bucket
    is_read BOOLEAN DEFAULT false NOT NULL
);

-- 2. Setup Row Level Security (RLS)
-- For a private gift project, we can require authentication, but for simplicity
-- you can enable anon inserts from the Companion App, or lock it down.
ALTER TABLE messages ENABLE ROW LEVEL SECURITY;

-- Allow anonymous inserts (if the Companion App uses anon key)
CREATE POLICY "Allow public inserts" 
ON messages FOR INSERT 
WITH CHECK (true);

-- Allow public reads (so the ESP32 can fetch them with just the anon key/URL)
CREATE POLICY "Allow public reads" 
ON messages FOR SELECT 
USING (true);

-- Allow public updates (so the ESP32 can mark 'is_read' = true when the user presses Enter)
CREATE POLICY "Allow public updates" 
ON messages FOR UPDATE 
USING (true);

-- ==============================================================================
-- Supabase Realtime
-- ==============================================================================
-- Enable Realtime for the messages table so the ESP32 WebSocket fires instantly
alter publication supabase_realtime add table messages;
