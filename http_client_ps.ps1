# HTTP Client using .NET classes
# filepath: http_client_ps.ps1

Write-Host "=== HTTP Client Demo (PowerShell) ===" -ForegroundColor Cyan
Write-Host ""

# Server options
Write-Host "Select server:" -ForegroundColor Yellow
Write-Host "  1. json.org"
Write-Host "  2. library.ru" 
Write-Host "  3. example.com"
$choice = Read-Host "Enter (1-3)"

switch ($choice) {
    "1" { $host = "www.json.org"; $port = 80 }
    "2" { $host = "www.library.ru"; $port = 80 }
    "3" { $host = "example.com"; $port = 80 }
    default { $host = "www.json.org"; $port = 80 }
}

Write-Host "`nConnecting to $host..." -ForegroundColor Green

try {
    # Create TCP connection
    $tcpClient = New-Object System.Net.Sockets.TcpClient($host, $port)
    $stream = $tcpClient.GetStream()
    $writer = New-Object System.IO.StreamWriter($stream)
    $reader = New-Object System.IO.StreamReader($stream)

    # Send HTTP GET request
    $request = "GET / HTTP/1.1`r`n"
    $request += "Host: $host`r`n"
    $request += "User-Agent: PowerShell-HTTP-Client/1.0`r`n"
    $request += "Connection: close`r`n"
    $request += "`r`n"

    Write-Host "Sending request:" -ForegroundColor Yellow
    Write-Host $request

    $writer.Write($request)
    $writer.Flush()

    # Receive response
    $response = ""
    $buffer = New-Object char[] 4096
    $bytesRead = $reader.Read($buffer, 0, 4096)
    
    while ($bytesRead -gt 0) {
        $response += [string]::new($buffer, 0, $bytesRead)
        $bytesRead = $reader.Read($buffer, 0, 4096)
    }

    Write-Host "`n=== Response (first 1000 chars) ===" -ForegroundColor Cyan
    Write-Host $response.Substring(0, [Math]::Min(1000, $response.Length))

    # Save to file
    $response | Out-File -FilePath "http_response.txt" -Encoding UTF8
    Write-Host "`nResponse saved to http_response.txt" -ForegroundColor Green

    # Cleanup
    $writer.Close()
    $reader.Close()
    $tcpClient.Close()

} catch {
    Write-Host "Error: $_" -ForegroundColor Red
}