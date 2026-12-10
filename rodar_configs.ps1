#powershell -ExecutionPolicy Bypass -File .\rodar_configs.ps1
# Roda todas as configs em sequência, sem precisar recompilar entre elas.
# Cada execução grava direto na pasta da config: <pasta>\convergencia_exec<N>.csv
# Também salva a saída do programa (com a seed) em <pasta>\log_exec<N>.txt

$instancias = 138,507,849,365,869,749,505,512,494,25,144,646,418,298,439,302,290,798,665,906,58,177,229,441,710,593,832,340,818,575,946,681,232
$execucoes = 3
$base = "testes_12_06"

# pop, mutacao, elitismo, pasta
$configs = @(
    @{ pop = 50;   mut = 1.0; elit = 0.01; pasta = "pop50_m1_elit1%" },
    @{ pop = 100;  mut = 1.0; elit = 0.01; pasta = "pop100_m1_elit1%" },
    @{ pop = 500;  mut = 1.0; elit = 0.01; pasta = "pop500_m1_elit1%" },
    @{ pop = 700;  mut = 1.0; elit = 0.01; pasta = "pop700_m1_elit1%" },
    @{ pop = 1000; mut = 1.0; elit = 0.01; pasta = "pop1000_m1_elit1%" },
    @{ pop = 300;  mut = 1.0; elit = 0.01; pasta = "pop300_m1_elit1%" },
    @{ pop = 600;  mut = 1.0; elit = 0.01; pasta = "pop600_m1_elit1%" },
    @{ pop = 800;  mut = 1.0; elit = 0.01; pasta = "pop800_m1_elit1%" }
)

$inv = [System.Globalization.CultureInfo]::InvariantCulture  # garante "0.05" com ponto, não vírgula

foreach ($c in $configs) {
    $pasta = Join-Path $base $c.pasta
    if (-not (Test-Path $pasta)) { New-Item -ItemType Directory -Force $pasta | Out-Null }

    $mut  = $c.mut.ToString($inv)
    $elit = $c.elit.ToString($inv)

    for ($e = 1; $e -le $execucoes; $e++) {
        $final   = Join-Path $pasta "convergencia_exec$e.csv"
        $parcial = Join-Path $pasta "convergencia_exec$e.parcial.csv"
        $log     = Join-Path $pasta "log_exec$e.txt"

        if (Test-Path $final) {
            Write-Host "[$(Get-Date -Format 'dd/MM HH:mm')] $($c.pasta) exec$e ja existe, pulando."
            continue
        }
        if (Test-Path $parcial) { Remove-Item $parcial }  # sobra de uma execução interrompida
        if (Test-Path $log)     { Remove-Item $log }

        Write-Host "[$(Get-Date -Format 'dd/MM HH:mm')] === $($c.pasta) - execucao $e de $execucoes ==="
        foreach ($i in $instancias) {
            Write-Host "[$(Get-Date -Format 'dd/MM HH:mm')]   instancia $i ..."
            "### instancia $i" | Out-File $log -Append -Encoding utf8
            .\teste.exe "instancias/$i.nsp" $c.pop $mut $elit $parcial | Out-File $log -Append -Encoding utf8
        }
        Move-Item $parcial $final
    }
}
Write-Host "[$(Get-Date -Format 'dd/MM HH:mm')] Terminou tudo!"
