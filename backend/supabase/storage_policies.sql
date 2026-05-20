-- ==============================================================================
-- HeartSync: Supabase Storage Bucket Policies
-- ==============================================================================

-- 1. Create a new public bucket called 'heartsync_assets'
-- (You usually do this in the Supabase Dashboard UI, but here is the SQL equivalent)
INSERT INTO storage.buckets (id, name, public) 
VALUES ('heartsync_assets', 'heartsync_assets', true);

-- 2. Set up Security Policies for the bucket

-- Allow anyone to upload images (Companion App)
CREATE POLICY "Allow public uploads"
ON storage.objects FOR INSERT 
WITH CHECK ( bucket_id = 'heartsync_assets' );

-- Allow anyone to view/download images (ESP32-S3)
CREATE POLICY "Allow public downloads"
ON storage.objects FOR SELECT 
USING ( bucket_id = 'heartsync_assets' );
