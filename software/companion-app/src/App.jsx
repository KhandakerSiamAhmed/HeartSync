import { useState, useRef } from 'react'
import ReactCrop, { centerCrop, makeAspectCrop } from 'react-image-crop'
import 'react-image-crop/dist/ReactCrop.css'
import imageCompression from 'browser-image-compression'
import { Send, Image as ImageIcon, Loader2 } from 'lucide-react'
import { supabase } from './lib/supabaseClient'

function App() {
  const [senderName, setSenderName] = useState('')
  const [messageBody, setMessageBody] = useState('')
  const [imgSrc, setImgSrc] = useState('')
  const [crop, setCrop] = useState()
  const [completedCrop, setCompletedCrop] = useState(null)
  const [isUploading, setIsUploading] = useState(false)
  const imgRef = useRef(null)

  function onSelectFile(e) {
    if (e.target.files && e.target.files.length > 0) {
      setCrop(undefined) // Makes crop preview update between images.
      const reader = new FileReader()
      reader.addEventListener('load', () => setImgSrc(reader.result?.toString() || ''))
      reader.readAsDataURL(e.target.files[0])
    }
  }

  function onImageLoad(e) {
    const { width, height } = e.currentTarget
    const crop = centerCrop(
      makeAspectCrop({ unit: '%', width: 90 }, 1, width, height),
      width, height
    )
    setCrop(crop)
  }

  // Generates the 240x240 compressed image blob from the crop coordinates
  async function generatePayloadBlob() {
    if (!completedCrop || !imgRef.current) return null;
    const image = imgRef.current;
    const canvas = document.createElement('canvas');
    const ctx = canvas.getContext('2d');
    if (!ctx) return null;

    // Scale to exact 240x240 as required by the ESP32 hardware
    canvas.width = 240;
    canvas.height = 240;

    const scaleX = image.naturalWidth / image.width;
    const scaleY = image.naturalHeight / image.height;

    ctx.drawImage(
      image,
      completedCrop.x * scaleX,
      completedCrop.y * scaleY,
      completedCrop.width * scaleX,
      completedCrop.height * scaleY,
      0, 0, 240, 240
    );

    return new Promise((resolve) => {
      canvas.toBlob(async (blob) => {
        if (!blob) return resolve(null);
        // Compress to < 40KB
        const options = {
          maxSizeMB: 0.04, // 40 KB
          maxWidthOrHeight: 240,
          useWebWorker: true,
          initialQuality: 0.8
        };
        try {
          const compressedFile = await imageCompression(blob, options);
          resolve(compressedFile);
        } catch (e) {
          console.error(e);
          resolve(blob); // fallback
        }
      }, 'image/jpeg');
    });
  }

  async function handleSend(e) {
    e.preventDefault();
    if (!senderName || !completedCrop) return;
    setIsUploading(true);

    try {
      const blob = await generatePayloadBlob();
      if (!blob) throw new Error("Failed to process image");

      const fileName = `${Date.now()}.jpg`;

      // 1. Upload to Storage
      const { data: uploadData, error: uploadError } = await supabase.storage
        .from('heartsync_assets')
        .upload(fileName, blob, { contentType: 'image/jpeg' });

      if (uploadError) throw uploadError;

      // 2. Insert into Database
      const { error: dbError } = await supabase
        .from('messages')
        .insert([
          { 
            sender_name: senderName, 
            message_body: messageBody, 
            image_path: uploadData.path 
          }
        ]);

      if (dbError) throw dbError;

      alert("Message sent successfully! 💖");
      
      // Reset form
      setSenderName('');
      setMessageBody('');
      setImgSrc('');
      setCompletedCrop(null);

    } catch (error) {
      console.error(error);
      alert("Error sending message: " + error.message);
    } finally {
      setIsUploading(false);
    }
  }

  return (
    <div className="glass-container">
      <div className="header">
        <h1>HeartSync Sender</h1>
        <p>Send a magical message to the mailbox!</p>
      </div>

      <form onSubmit={handleSend}>
        <div className="input-group">
          <label className="input-label">Your Name (Max 14 chars)</label>
          <input 
            type="text" 
            className="text-input" 
            maxLength={14}
            value={senderName}
            onChange={(e) => setSenderName(e.target.value)}
            placeholder="E.g., Romeo"
            required 
          />
        </div>

        <div className="input-group">
          <label className="input-label">Message</label>
          <textarea 
            className="text-input" 
            rows={3}
            value={messageBody}
            onChange={(e) => setMessageBody(e.target.value)}
            placeholder="I miss you so much!"
          />
        </div>

        {!imgSrc ? (
          <label className="upload-area">
            <input type="file" accept="image/*" className="hidden-input" onChange={onSelectFile} />
            <ImageIcon className="upload-icon" />
            <p>Tap to select a photo</p>
          </label>
        ) : (
          <div className="crop-container">
            <ReactCrop
              crop={crop}
              onChange={(_, percentCrop) => setCrop(percentCrop)}
              onComplete={(c) => setCompletedCrop(c)}
              aspect={1}
            >
              <img ref={imgRef} src={imgSrc} onLoad={onImageLoad} style={{ maxHeight: '50vh' }} />
            </ReactCrop>
          </div>
        )}

        {imgSrc && (
          <div className="input-group" style={{ textAlign: 'center', marginTop: '1rem' }}>
             <button type="button" onClick={() => setImgSrc('')} style={{ background: 'transparent', border: 'none', color: '#ff2a6d', cursor: 'pointer', textDecoration: 'underline' }}>
               Choose different photo
             </button>
          </div>
        )}

        <button type="submit" className="btn" disabled={!senderName || !completedCrop || isUploading}>
          {isUploading ? (
            <><Loader2 className="animate-spin" style={{marginRight: '8px'}} /> Uploading...</>
          ) : (
            <><Send size={20} style={{marginRight: '8px'}} /> Send Message</>
          )}
        </button>
      </form>
    </div>
  )
}

export default App
