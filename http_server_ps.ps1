# HTTP Server using .NET TCP Listener
# filepath: http_server_ps.ps1

param(
    [int]$port = 8080
)

Write-Host "=== HTTP Server Demo (PowerShell) ===" -ForegroundColor Cyan
Write-Host "Starting HTTP server on port $port..." -ForegroundColor Green
Write-Host "Open browser and navigate to http://localhost:$port" -ForegroundColor Yellow
Write-Host "Press Ctrl+C to stop`n" -ForegroundColor Yellow

# Create TCP listener
$listener = New-Object System.Net.Sockets.TcpListener([System.Net.IPAddress]::Any, $port)
$listener.Start()

while ($true) {
    Write-Host "Waiting for connection..." -ForegroundColor Gray
    
    $client = $listener.AcceptTcpClient()
    Write-Host "Client connected!" -ForegroundColor Green
    
    try {
        $stream = $client.GetStream()
        $reader = New-Object System.IO.StreamReader($stream)
        $writer = New-Object System.IO.StreamWriter($stream)
        
        # Read HTTP request
        $request = $reader.ReadLine()
        Write-Host "Request: $request" -ForegroundColor Cyan
        
        # Read remaining headers
        while ($reader.Peek() -ne -1) {
            $line = $reader.ReadLine()
            if ([string]::IsNullOrWhiteSpace($line)) { break }
            Write-Host "  $line" -ForegroundColor Gray
        }
        
        # Create HTTP response
        $body = @"
<html>
<head><title>HTTP Server</title></head>
<body>
<h1>Добро пожаловать на HTTP-сервер!</h1>
<p>Этот сервер работает на PowerShell с использованием TCP-сокетов.</p>
<p>Текущее время: $(Get-Date -Format "HH:mm:ss")</p>
</body>
</html>
"@
        
        $response = "HTTP/1.1 200 OK`r`n"
        $response += "Content-Type: text/html; charset=utf-8`r`n"
        $response += "Content-Length: $($body.Length)`r`n"
        $response += "Connection: close`r`n"
        $response += "`r`n"
        $response += $body
        
        # Send response
        $writer.Write($response)
        $writer.Flush()
        
        Write-Host "Response sent!" -ForegroundColor Green
        
        # Cleanup
        $writer.Close()
        $reader.Close()
        
    } catch {
        Write-Host "Error: $_" -ForegroundColor Red
    }
    
    $client.Close()
    Write-Host "Client disconnected`n" -ForegroundColor Gray
}

$listener.Stop()