# HTTP Client Demo - Run all tests
# filepath: run_demo.ps1

Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  HTTP Client-Server Demo" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Test 1: HTTP Client to json.org
Write-Host "[Test 1] Connecting to www.json.org..." -ForegroundColor Yellow

try {
    $tcpClient = New-Object System.Net.Sockets.TcpClient("www.json.org", 80)
    $stream = $tcpClient.GetStream()
    $writer = New-Object System.IO.StreamWriter($stream)
    $reader = New-Object System.IO.StreamReader($stream)

    $request = "GET / HTTP/1.1`r`nHost: www.json.org`r`nUser-Agent: PowerShell-HTTP-Client/1.0`r`nConnection: close`r`n`r`n"
    
    $writer.Write($request)
    $writer.Flush()

    $response = ""
    $buffer = New-Object char[] 4096
    $bytesRead = $reader.Read($buffer, 0, 4096)
    
    while ($bytesRead -gt 0) {
        $response += [string]::new($buffer, 0, $bytesRead)
        $bytesRead = $reader.Read($buffer, 0, 4096)
    }

    Write-Host "Success! Response received from json.org" -ForegroundColor Green
    Write-Host "Response length: $($response.Length) chars" -ForegroundColor Gray
    
    $writer.Close()
    $reader.Close()
    $tcpClient.Close()
    
} catch {
    Write-Host "Error: $_" -ForegroundColor Red
}

Write-Host ""
Write-Host "[Test 2] Connecting to library.ru..." -ForegroundColor Yellow

try {
    $tcpClient = New-Object System.Net.Sockets.TcpClient("www.library.ru", 80)
    $stream = $tcpClient.GetStream()
    $writer = New-Object System.IO.StreamWriter($stream)
    $reader = New-Object System.IO.StreamReader($stream)

    $request = "GET / HTTP/1.1`r`nHost: www.library.ru`r`nUser-Agent: PowerShell-HTTP-Client/1.0`r`nConnection: close`r`n`r`n"
    
    $writer.Write($request)
    $writer.Flush()

    $response = ""
    $buffer = New-Object char[] 4096
    $bytesRead = $reader.Read($buffer, 0, 4096)
    
    while ($bytesRead -gt 0) {
        $response += [string]::new($buffer, 0, $bytesRead)
        $bytesRead = $reader.Read($buffer, 0, 4096)
    }

    Write-Host "Success! Response received from library.ru" -ForegroundColor Green
    
    $writer.Close()
    $reader.Close()
    $tcpClient.Close()
    
} catch {
    Write-Host "Error: $_" -ForegroundColor Red
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  All tests completed!" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan