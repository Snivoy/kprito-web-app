from flask import Flask, render_template, request, send_file
import subprocess
import os

app = Flask(__name__)

UPLOAD_FOLDER = 'temp_files'
if not os.path.exists(UPLOAD_FOLDER):
    os.makedirs(UPLOAD_FOLDER)

@app.route('/')
def home():
    return render_template('index.html')

@app.route('/proses', methods=['POST'])
def proses_file():
    if 'file' not in request.files:
        return "Tidak ada file yang diunggah", 400
    
    file = request.files['file']
    password = request.form['password']
    mode = request.form['mode']

    if file.filename == '' or not password:
        return "File dan Password wajib diisi!", 400

    in_filepath = os.path.join(UPLOAD_FOLDER, file.filename)
    file.save(in_filepath)

    if mode == 'enc':
        out_filename = file.filename + '.enc'
    else:
        out_filename = file.filename[:-4] if file.filename.endswith('.enc') else 'hasil_' + file.filename
    
    out_filepath = os.path.join(UPLOAD_FOLDER, out_filename)

    try:
        eksekusi = "cipher.exe" if os.name == 'nt' else "./cipher"
        subprocess.run([eksekusi, mode, in_filepath, out_filepath, password], check=True)
        return send_file(out_filepath, as_attachment=True)
    except Exception as e:
        return f"Terjadi kesalahan saat memproses: {e}", 500

if __name__ == '__main__':
    # host='0.0.0.0' sangat penting agar Docker bisa diakses
    app.run(host='0.0.0.0', port=5000)
