# OS dasar yang ringan + Python
FROM python:3.9-slim

# Install GCC untuk compile program C
RUN apt-get update && apt-get install -y gcc

# Buat folder kerja di dalam kontainer
WORKDIR /app

# Salin semua file proyek ke dalam kontainer
COPY app_web.py .
COPY cipher.c .
COPY templates/ templates/

# Install Flask
RUN pip install Flask

# Compile C di dalam kontainer Linux
RUN gcc cipher.c -o cipher

# Buka port 5000
EXPOSE 5000

# Perintah menjalankan server
CMD ["python", "app_web.py"]
