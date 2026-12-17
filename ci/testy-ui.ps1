param(
	[Parameter(Mandatory = $true)] [string]$Exe,
	[Parameter(Mandatory = $true)] [string]$Wynik,
	[Parameter(Mandatory = $true)] [string]$Haslo
)
# Testy UI aplikacji BazaMySQL (Krok 8 + zadania dodatkowe) – Windows PowerShell 5.1 + UI Automation
$ErrorActionPreference = 'Stop'
Add-Type -AssemblyName WindowsBase, UIAutomationClient, UIAutomationTypes, System.Windows.Forms, System.Drawing
Add-Type @"
using System;
using System.Text;
using System.Runtime.InteropServices;
public static class Win {
	[DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr SendMessage(IntPtr h, int m, IntPtr w, string l);
	[DllImport("user32.dll", CharSet = CharSet.Unicode)] static extern IntPtr SendMessage(IntPtr h, int m, IntPtr w, StringBuilder l);
	public static void UstawTekst(IntPtr h, string t) { SendMessage(h, 0x000C, IntPtr.Zero, t); }
	public static string Tekst(IntPtr h) { StringBuilder b = new StringBuilder(4096); SendMessage(h, 0x000D, (IntPtr)4096, b); return b.ToString(); }
	[DllImport("user32.dll")] public static extern bool SetForegroundWindow(IntPtr h);
	[DllImport("user32.dll")] public static extern bool SetCursorPos(int x, int y);
	[DllImport("user32.dll")] public static extern void mouse_event(uint f, uint x, uint y, uint d, UIntPtr e);
	[StructLayout(LayoutKind.Sequential)] public struct PT { public int X; public int Y; }
	[DllImport("user32.dll")] public static extern bool ClientToScreen(IntPtr h, ref PT p);
	public static int[] Klient(IntPtr h) { PT p = new PT(); ClientToScreen(h, ref p); return new int[] { p.X, p.Y }; }
	public static void Click(int x, int y) {
		SetCursorPos(x, y);
		mouse_event(2, 0, 0, 0, UIntPtr.Zero);
		mouse_event(4, 0, 0, 0, UIntPtr.Zero);
	}
}
"@

$AE = [System.Windows.Automation.AutomationElement]
$TS = [System.Windows.Automation.TreeScope]
$CT = [System.Windows.Automation.ControlType]
$PRAWDA = [System.Windows.Automation.Condition]::TrueCondition
$log = Join-Path $Wynik 'testy.txt'
$script:bledy = 0
$script:zaliczone = 0
$script:glowne = $null
$script:kategorie = $null

function Loguj([string]$t) { Add-Content -Path $log -Value $t -Encoding UTF8; Write-Host $t }
function Warunek($wl, $wartosc) { New-Object System.Windows.Automation.PropertyCondition($wl, $wartosc) }
$env:MYSQL_PWD = 'root'
function Sql([string]$q) {
	$stary = $ErrorActionPreference; $ErrorActionPreference = 'Continue'
	try { $w = & mysql -uroot -N -B --default-character-set=utf8mb4 -e $q sakila 2>$null }
	finally { $ErrorActionPreference = $stary }
	(($w | ForEach-Object { "$_" }) -join "`n").Trim()
}

function Czekaj([scriptblock]$warunek, [int]$ms = 15000) {
	$sw = [Diagnostics.Stopwatch]::StartNew()
	while ($sw.ElapsedMilliseconds -lt $ms) {
		try { $r = & $warunek; if ($r) { return $r } } catch { }
		Start-Sleep -Milliseconds 200
	}
	return $null
}

$RAW = [System.Windows.Automation.TreeWalker]::RawViewWalker
function Przejdz($korzen, [scriptblock]$pasuje, [int]$glebokosc = 8, [switch]$Wszystkie, [switch]$BezSiatek) {
	$wyniki = New-Object System.Collections.ArrayList
	$stos = New-Object System.Collections.Stack
	$stos.Push(@($korzen, 0))
	while ($stos.Count -gt 0) {
		$el, $g = $stos.Pop()
		if ($g -gt 0) {
			$ok = $false
			try { $ok = & $pasuje $el } catch { }
			if ($ok) { [void]$wyniki.Add($el); if (-not $Wszystkie) { return $el } }
		}
		$zejdz = $g -lt $glebokosc
		if ($zejdz -and $BezSiatek -and $g -gt 0) {
			try { $t = $el.Current.ControlType; if ($t -eq $CT::DataGrid -or $t -eq $CT::Table) { $zejdz = $false } } catch { }
		}
		if ($zejdz) {
			$dzieci = New-Object System.Collections.ArrayList
			try {
				$d = $RAW.GetFirstChild($el)
				while ($d) { [void]$dzieci.Add($d); $d = $RAW.GetNextSibling($d) }
			} catch { }
			for ($i = $dzieci.Count - 1; $i -ge 0; $i--) { $stos.Push(@($dzieci[$i], ($g + 1))) }
		}
	}
	if ($Wszystkie) { return ,$wyniki }
	return $null
}

# środki kontrolek we współrzędnych obszaru klienta (z kodu projektanta)
$UKLAD = @{
	'Aktorzy (sakila)' = @{
		txtSzukaj = @(323, 22); btnOdswiez = @(635, 21); btnEksport = @(731, 21); btnKategorie = @(827, 21)
		grdAktorzy = @(292, 300); grdFilmy = @(724, 300); grpFilmy = @(600, 44)
		btnPoprzednia = @(62, 421); btnNastepna = @(168, 421); lblStrona = @(250, 421); cmbNaStrone = @(420, 421)
		chkEdycjaSiatki = @(669, 422); btnZapiszSiatke = @(817, 421)
		txtImie = @(185, 471); txtNazwisko = @(578, 471); btnWyczysc = @(819, 470)
		btnDodaj = @(607, 508); btnZapisz = @(713, 508); btnUsun = @(819, 508); statusStrip1 = @(30, 550)
	}
	'Kategorie (sakila)' = @{
		txtSzukaj = @(269, 22); btnOdswiez = @(527, 21); grdKategorie = @(292, 250)
		txtNazwa = @(269, 344); btnWyczysc = @(519, 343); btnDodaj = @(307, 381); btnZapisz = @(413, 381)
		btnUsun = @(519, 381); statusStrip1 = @(30, 430)
	}
}
function NaPunkcie($okno, [string]$id) {
	$u = $UKLAD[$okno.Current.Name]
	if (-not $u -or -not $u.ContainsKey($id)) { return $null }
	$k = [Win]::Klient([IntPtr]$okno.Current.NativeWindowHandle)
	$pt = New-Object System.Windows.Point(($k[0] + $u[$id][0]), ($k[1] + $u[$id][1]))
	return $AE::FromPoint($pt)
}

$script:pamiec = @{}
function El($okno, [string]$id) {
	$klucz = "$($okno.Current.NativeWindowHandle)|$id"
	if ($script:pamiec.ContainsKey($klucz)) { return $script:pamiec[$klucz] }
	# AutomationId kontrolek WinForms jest tu liczbą, więc szukamy po położeniu z projektanta
	$e = NaPunkcie $okno $id
	if (-not $e) { $e = Przejdz $okno { param($x) $x.Current.AutomationId -eq $id } 8 -BezSiatek }
	if (-not $e) { throw "brak kontrolki $id" }
	# zapamiętujemy tylko kontrolki z własnym oknem; komórki siatki znikają po odświeżeniu listy
	if ($e.Current.NativeWindowHandle -ne 0) { $script:pamiec[$klucz] = $e }
	return $e
}
# pola tekstowe WinForms: tekst przez WM_GETTEXT / WM_SETTEXT (zdarzenie TextChanged działa normalnie)
function Wartosc($okno, [string]$id) {
	$e = El $okno $id
	$h = $e.Current.NativeWindowHandle
	if ($h -ne 0) { return [Win]::Tekst([IntPtr]$h) }
	$wz = $null
	if ($e.TryGetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern, [ref]$wz)) { return $wz.Current.Value }
	return $e.Current.Name
}
function Ustaw($okno, [string]$id, [string]$t) {
	$e = El $okno $id
	$h = $e.Current.NativeWindowHandle
	if ($h -ne 0) { [Win]::UstawTekst([IntPtr]$h, $t) }
	else { $e.GetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern).SetValue($t) }
	Start-Sleep -Milliseconds 150
}
function Klik($e) {
	$r = $e.Current.BoundingRectangle
	if ($r.Width -le 0) { throw "element poza ekranem: $($e.Current.Name)" }
	[Win]::Click([int]($r.X + $r.Width / 2), [int]($r.Y + $r.Height / 2))
	Start-Sleep -Milliseconds 400
}
function KlikId($okno, [string]$id) {
	[void][Win]::SetForegroundWindow([IntPtr]$okno.Current.NativeWindowHandle)
	Klik (El $okno $id)
}
function Status($okno) {
	$e = El $okno 'statusStrip1'
	if ($e.Current.ControlType -ne $CT::StatusBar) {
		$n = $e.Current.Name
		if ($n -and $n -ne 'statusStrip1') { return $n }
		$p = $RAW.GetParent($e); if ($p) { $e = $p }
	}
	$d = $RAW.GetFirstChild($e)
	while ($d) { if ($d.Current.Name) { return $d.Current.Name }; $d = $RAW.GetNextSibling($d) }
	return ''
}
function CzekajStatus($okno, [string]$wzor, [int]$ms = 15000) {
	$s = Czekaj { $t = Status $okno; if ($t -match $wzor) { $t } } $ms
	if (-not $s) { throw "status '$(Status $okno)' nie pasuje do '$wzor'" }
	return $s
}
function Nazwa($okno, [string]$id) { (El $okno $id).Current.Name }
function Fokus($okno, [string]$id) {
	$e = El $okno $id
	while ($e -and $e.Current.NativeWindowHandle -eq 0) { $e = $RAW.GetParent($e) }
	$e.SetFocus()
	Start-Sleep -Milliseconds 200
}

function Dialog([string]$tytul, [int]$ms = 8000) {
	$d = Czekaj {
		$x = Przejdz $AE::RootElement { param($e) $e.Current.Name -eq $tytul -and $e.Current.ControlType -eq $CT::Window } 3
		$x
	} $ms
	if (-not $d) { throw "nie pojawiło się okno '$tytul'" }
	return $d
}
function TrescDialogu($d) {
	(Przejdz $d { param($e) [bool]$e.Current.Name } 4 -Wszystkie | ForEach-Object { $_.Current.Name }) -join ' | '
}
function Przycisk($d, [string[]]$nazwy) {
	# przyciski Win32 bywają widoczne w UI Automation jako Button albo Pane
	$b = Przejdz $d { param($e) ($e.Current.ControlType -eq $CT::Button -or $e.Current.ControlType -eq $CT::Pane) -and ($nazwy -contains $e.Current.Name) } 4
	if ($b) { Klik $b; return }
	throw "brak przycisku $($nazwy -join '/')"
}

function Zrzut($okno, [string]$plik) {
	$r = $okno.Current.BoundingRectangle
	$bmp = New-Object System.Drawing.Bitmap([int]$r.Width, [int]$r.Height)
	$g = [System.Drawing.Graphics]::FromImage($bmp)
	$g.CopyFromScreen([int]$r.X, [int]$r.Y, 0, 0, $bmp.Size)
	$bmp.Save((Join-Path $Wynik $plik), [System.Drawing.Imaging.ImageFormat]::Png)
	$g.Dispose(); $bmp.Dispose()
}
function ZrzutEkranu([string]$plik) {
	$b = [System.Windows.Forms.Screen]::PrimaryScreen.Bounds
	$bmp = New-Object System.Drawing.Bitmap($b.Width, $b.Height)
	$g = [System.Drawing.Graphics]::FromImage($bmp)
	$g.CopyFromScreen($b.X, $b.Y, 0, 0, $bmp.Size)
	$bmp.Save((Join-Path $Wynik $plik), [System.Drawing.Imaging.ImageFormat]::Png)
	$g.Dispose(); $bmp.Dispose()
}

# komórka siatki o podanej wartości (szuka wśród wierszy siatki)
function Siatka($okno, [string]$id) {
	$e = El $okno $id
	# siatka to najbliższy element z własnym oknem (HWND); wiersze i komórki go nie mają
	while ($e -and $e.Current.NativeWindowHandle -eq 0) { $e = $RAW.GetParent($e) }
	if (-not $e) { throw "nie znaleziono siatki $id" }
	return $e
}
function Komorka($okno, [string]$siatka, [string]$tekst) {
	$g = Siatka $okno $siatka
	$c = Przejdz $g {
		param($e)
		$wz = $null
		if ($e.TryGetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern, [ref]$wz)) { return $wz.Current.Value -eq $tekst }
		return $false
	} 3
	if (-not $c) { DrzewoDoPliku $g ("siatka_" + $siatka + ".txt") }
	if (-not $c) { throw "brak komórki '$tekst' w $siatka" }
	return $c
}

function DrzewoDoPliku($korzen, [string]$plik) {
	$linie = New-Object System.Collections.ArrayList
	$stos = New-Object System.Collections.Stack
	$stos.Push(@($korzen, 0))
	while ($stos.Count -gt 0 -and $linie.Count -lt 400) {
		$el, $g = $stos.Pop()
		try {
			$c = $el.Current
			$wz = $null; $war = ''
			if ($el.TryGetCurrentPattern([System.Windows.Automation.ValuePattern]::Pattern, [ref]$wz)) { $war = " value='$($wz.Current.Value)'" }
			[void]$linie.Add(('  ' * $g) + "$($c.ControlType.ProgrammaticName) name='$($c.Name)' id='$($c.AutomationId)' class='$($c.ClassName)' rect=$($c.BoundingRectangle)$war")
		} catch { [void]$linie.Add(('  ' * $g) + "(błąd: $($_.Exception.Message))") }
		if ($g -lt 4) {
			$dzieci = New-Object System.Collections.ArrayList
			try { $d = $RAW.GetFirstChild($el); while ($d) { [void]$dzieci.Add($d); $d = $RAW.GetNextSibling($d) } } catch { }
			for ($i = [Math]::Min($dzieci.Count, 12) - 1; $i -ge 0; $i--) { $stos.Push(@($dzieci[$i], ($g + 1))) }
		}
	}
	$linie | Set-Content (Join-Path $Wynik $plik) -Encoding UTF8
}

function Test([string]$nr, [string]$opis, [scriptblock]$cialo) {
	try {
		$w = & $cialo
		$script:zaliczone++
		Loguj "OK    $nr  $opis  ::  $w"
	}
	catch {
		$script:bledy++
		Loguj "BŁĄD  $nr  $opis  ::  $($_.Exception.Message)"
		try { ZrzutEkranu ("blad_" + ($nr -replace '[^0-9A-Za-z]', '_') + ".png") } catch { }
		# zamknij ewentualne okienko komunikatu, żeby kolejne testy mogły działać
		foreach ($t in 'Błąd', 'Brak danych', 'Potwierdzenie', 'Niezapisane zmiany', 'Eksport CSV') {
			try { $d = Dialog $t 300; Przycisk $d @('OK', 'No', 'Nie', 'Cancel', 'Anuluj') } catch { }
		}
	}
}
function Oczekuj($warunek, [string]$opis) { if (-not $warunek) { throw $opis } }

function Uruchom([string]$haslo) {
	if ($haslo) { $env:LAB_MYSQL_HASLO = $haslo } else { Remove-Item Env:LAB_MYSQL_HASLO -ErrorAction SilentlyContinue }
	$p = Start-Process -FilePath $Exe -WorkingDirectory (Split-Path $Exe) -PassThru
	$o = Czekaj { $AE::RootElement.FindFirst($TS::Children, (Warunek $AE::ProcessIdProperty $p.Id)) } 30000
	if (-not $o) { throw "okno aplikacji się nie pojawiło" }
	[void][Win]::SetForegroundWindow([IntPtr]$o.Current.NativeWindowHandle)
	return @($p, $o)
}

Loguj "== Testy UI $(Get-Date -Format s) =="
$p, $script:glowne = Uruchom $Haslo
$G = $script:glowne
Loguj "Okno: $($G.Current.Name), rozmiar $($G.Current.BoundingRectangle), klient od $([Win]::Klient([IntPtr]$G.Current.NativeWindowHandle) -join ',')"
Start-Sleep -Seconds 3
try { DrzewoDoPliku $G 'uia-drzewo.txt' } catch { Loguj "drzewo: $($_.Exception.Message)" }
foreach ($id in 'txtSzukaj', 'txtImie', 'statusStrip1', 'grdAktorzy', 'grpFilmy') {
	try { $e = NaPunkcie $G $id; Loguj "punkt $id -> $($e.Current.ControlType.ProgrammaticName) '$($e.Current.Name)' id='$($e.Current.AutomationId)'" } catch { Loguj "punkt ${id}: $($_.Exception.Message)" }
}

Test '1' 'Start programu: 200 rekordów, filmy pierwszego aktora' {
	$s = CzekajStatus $G '^Liczba rekordów: 200$'
	$f = Czekaj { $n = Nazwa $G 'grpFilmy'; if ($n -match '^Filmy aktora \(\d+\)$') { $n } }
	Oczekuj $f "filmy: $(Nazwa $G 'grpFilmy')"
	Oczekuj ((Wartosc $G 'txtImie') -ne '') 'pole Imię puste mimo zaznaczonego wiersza'
	Start-Sleep -Milliseconds 500
	Zrzut $G 'zrzut-ekranu.png'
	"$s; $f; zaznaczony: $(Wartosc $G 'txtImie') $(Wartosc $G 'txtNazwisko')"
}

Test '2' 'Wyszukiwanie "ed" zawęża listę' {
	$ile = Sql "SELECT COUNT(*) FROM actor WHERE first_name LIKE '%ed%' OR last_name LIKE '%ed%'"
	Ustaw $G 'txtSzukaj' 'ed'
	$s = CzekajStatus $G "^Liczba rekordów: $ile$"
	Oczekuj ([int]$ile -lt 200 -and [int]$ile -gt 0) "ile=$ile"
	Zrzut $G 'test02_ed.png'
	"$s (baza: $ile)"
}

Test '4d' 'Opóźnione wyszukiwanie: lista zmienia się dopiero po ~300 ms' {
	Ustaw $G 'txtSzukaj' 'NIC_TAKIEGO'
	$od = Status $G
	Start-Sleep -Milliseconds 100
	$po100 = Status $G
	$s = CzekajStatus $G '^Liczba rekordów: 0$'
	Oczekuj ($po100 -notmatch '^Liczba rekordów: 0$') "po 100 ms już był wynik: $po100"
	"po 100 ms: '$po100', potem: '$s'"
}

Test '3' 'Fraza bez wyników: pusta siatka, pola edycji wyczyszczone' {
	Ustaw $G 'txtSzukaj' 'xyzxyz'
	$s = CzekajStatus $G '^Liczba rekordów: 0$'
	Oczekuj ((Wartosc $G 'txtImie') -eq '' -and (Wartosc $G 'txtNazwisko') -eq '') 'pola nie są puste'
	$f = Czekaj { $n = Nazwa $G 'grpFilmy'; if ($n -eq 'Filmy aktora') { $n } } 5000
	Oczekuj $f "filmy: $(Nazwa $G 'grpFilmy')"
	$s
}

Test '9' "SQL injection ' OR '1'='1 jako zwykły tekst" {
	Ustaw $G 'txtSzukaj' "' OR '1'='1"
	$s = CzekajStatus $G '^Liczba rekordów: 0$'
	Ustaw $G 'txtSzukaj' ''
	CzekajStatus $G '^Liczba rekordów: 200$' | Out-Null
	$s
}

Test '4' 'Dodanie aktora z pustym nazwiskiem: ostrzeżenie, brak zapisu' {
	KlikId $G 'btnWyczysc'
	Ustaw $G 'txtImie' 'ANNA'
	Ustaw $G 'txtNazwisko' ''
	KlikId $G 'btnDodaj'
	$d = Dialog 'Brak danych'
	$t = TrescDialogu $d
	ZrzutEkranu 'test04_ostrzezenie.png'
	Przycisk $d @('OK')
	Oczekuj ($t -match 'Podaj imię i nazwisko') "treść: $t"
	$ile = Sql 'SELECT COUNT(*) FROM actor'
	Oczekuj ($ile -eq '200') "w bazie $ile rekordów"
	"$t; w bazie $ile"
}

$script:idAnna = 0
Test '5' 'Dodanie poprawnego aktora: zaznaczony, pola puste, klik wiersza wczytuje dane' {
	Ustaw $G 'txtImie' 'anna'
	Ustaw $G 'txtNazwisko' 'testowa'
	KlikId $G 'btnDodaj'
	$s = CzekajStatus $G '^Dodano aktora \(id = (\d+)\)$'
	$script:idAnna = [int]($s -replace '\D', '')
	$wbazie = Sql "SELECT CONCAT(first_name, ' ', last_name) FROM actor WHERE actor_id = $($script:idAnna)"
	Oczekuj ($wbazie -eq 'ANNA TESTOWA') "w bazie: '$wbazie'"
	Oczekuj ((Wartosc $G 'txtImie') -eq '' -and (Wartosc $G 'txtNazwisko') -eq '') 'pola nie zostały wyczyszczone'
	Zrzut $G 'test05_dodano.png'
	Klik (Komorka $G 'grdAktorzy' 'TESTOWA')
	$imie = Czekaj { $v = Wartosc $G 'txtImie'; if ($v -eq 'ANNA') { $v } } 5000
	Oczekuj $imie "po kliknięciu wiersza: '$(Wartosc $G 'txtImie')' '$(Wartosc $G 'txtNazwisko')'"
	"$s; baza: $wbazie; po kliknięciu: $(Wartosc $G 'txtImie') $(Wartosc $G 'txtNazwisko')"
}

Test '6' 'Edycja nazwiska na PRÓBNA' {
	Ustaw $G 'txtNazwisko' 'PRÓBNA'
	KlikId $G 'btnZapisz'
	$s = CzekajStatus $G "^Zapisano zmiany \(id = $($script:idAnna)\)$"
	Oczekuj ((Wartosc $G 'txtImie') -eq 'ANNA' -and (Wartosc $G 'txtNazwisko') -eq 'PRÓBNA') "po zapisie w polach: $(Wartosc $G 'txtImie') $(Wartosc $G 'txtNazwisko')"
	$hex = Sql "SELECT HEX(last_name) FROM actor WHERE actor_id = $($script:idAnna)"
	Oczekuj ($hex -eq '5052C393424E41') "HEX w bazie: $hex"
	Komorka $G 'grdAktorzy' 'PRÓBNA' | Out-Null
	"$s; baza: PRÓBNA ($hex)"
}

Test '7' 'Usunięcie własnego rekordu po potwierdzeniu' {
	Klik (Komorka $G 'grdAktorzy' 'PRÓBNA')
	KlikId $G 'btnUsun'
	$d = Dialog 'Potwierdzenie'
	$t = TrescDialogu $d
	Przycisk $d @('Yes', 'Tak')
	$s = CzekajStatus $G "^Usunięto aktora \(id = $($script:idAnna)\)$"
	$ile = Sql "SELECT COUNT(*) FROM actor WHERE actor_id = $($script:idAnna)"
	Oczekuj ($ile -eq '0') 'rekord nadal w bazie'
	"$t -> $s"
}

Test '8' 'Usunięcie PENELOPE GUINESS: komunikat o powiązanych danych (1451), rekord zostaje' {
	Ustaw $G 'txtSzukaj' 'GUINESS'
	CzekajStatus $G '^Liczba rekordów: 3$' | Out-Null
	Klik (Komorka $G 'grdAktorzy' 'PENELOPE')
	Oczekuj ((Wartosc $G 'txtImie') -eq 'PENELOPE') 'nie wybrano PENELOPE'
	KlikId $G 'btnUsun'
	Przycisk (Dialog 'Potwierdzenie') @('Yes', 'Tak')
	$d = Dialog 'Błąd'
	$t = TrescDialogu $d
	ZrzutEkranu 'test08_blad_1451.png'
	Przycisk $d @('OK')
	Oczekuj ($t -match 'powiązane inne dane') "treść: $t"
	$ile = Sql "SELECT COUNT(*) FROM actor WHERE first_name = 'PENELOPE' AND last_name = 'GUINESS'"
	Oczekuj ($ile -eq '1') 'rekord zniknął'
	"$t; status: $(Status $G)"
}

$script:idJan = 0
Test '11' 'Wyczyść przy zaznaczonym aktorze, potem Dodaj dodaje nowego' {
	Ustaw $G 'txtSzukaj' ''
	$ile0 = Sql 'SELECT COUNT(*) FROM actor'
	CzekajStatus $G "^Liczba rekordów: $ile0$" | Out-Null
	$przed = "$(Wartosc $G 'txtImie') $(Wartosc $G 'txtNazwisko')"
	Oczekuj ($przed.Trim() -ne '') 'brak zaznaczonego aktora'
	KlikId $G 'btnWyczysc'
	Oczekuj ((Wartosc $G 'txtImie') -eq '' -and (Wartosc $G 'txtNazwisko') -eq '') 'Wyczyść nie wyczyścił pól'
	Ustaw $G 'txtImie' 'jan'
	Ustaw $G 'txtNazwisko' 'kowalski'
	KlikId $G 'btnDodaj'
	$s = CzekajStatus $G '^Dodano aktora \(id = (\d+)\)$'
	$script:idJan = [int]($s -replace '\D', '')
	$ile = Sql 'SELECT COUNT(*) FROM actor'
	Oczekuj ([int]$ile -eq [int]$ile0 + 1) "w bazie $ile (było $ile0)"
	Oczekuj ((Sql "SELECT CONCAT(first_name, ' ', last_name) FROM actor WHERE actor_id = $($script:idJan)") -eq 'JAN KOWALSKI') 'brak JAN KOWALSKI w bazie'
	"zaznaczony był: $przed; $s; w bazie $ile (było $ile0)"
}

Test 'D3' 'Stronicowanie: 25 na stronę, Następna, powrót do Wszystkie' {
	$ile = Sql 'SELECT COUNT(*) FROM actor'
	$stron = [Math]::Ceiling([int]$ile / 25)
	$zazn = Sql "SELECT last_name FROM actor WHERE actor_id = $($script:idJan)"   # zaznaczony po teście 11
	Fokus $G 'cmbNaStrone'
	[System.Windows.Forms.SendKeys]::SendWait('{DOWN}')
	try {
		$s = CzekajStatus $G "^Liczba rekordów: $ile \(na tej stronie: 25\)$"
		$str1 = Nazwa $G 'lblStrona'
		Oczekuj ($str1 -match "^Strona \d+ z $stron$") "etykieta: $str1"
		Oczekuj ((Wartosc $G 'txtNazwisko') -eq $zazn) "po zmianie trybu w polach: $(Wartosc $G 'txtNazwisko'), zaznaczony: $zazn"
		$nr = [int]($str1 -replace '^Strona (\d+) z.*$', '$1')
		if ($nr -gt 1) { KlikId $G 'btnPoprzednia' } else { KlikId $G 'btnNastepna' }
		$str2 = Czekaj { $n = Nazwa $G 'lblStrona'; if ($n -ne $str1) { $n } } 8000
		if ($nr -gt 1) { KlikId $G 'btnNastepna' } else { KlikId $G 'btnPoprzednia' }
		$str3 = Czekaj { $n = Nazwa $G 'lblStrona'; if ($n -eq $str1) { $n } } 8000
		Zrzut $G 'test_d3_strony.png'
		Oczekuj ($str2 -and $str3) "przyciski stron: '$str1' -> '$str2' -> '$str3'"
	}
	finally {
		Fokus $G 'cmbNaStrone'
		[System.Windows.Forms.SendKeys]::SendWait('{HOME}')
		Start-Sleep -Milliseconds 500
	}
	CzekajStatus $G "^Liczba rekordów: $ile$" | Out-Null
	"$s; w polach $zazn; $str1 -> $str2 -> $str3"
}

Test 'D3b' 'Po odświeżeniu listy pola i filmy pokazują zaznaczony wiersz' {
	$nazw = Wartosc $G 'txtNazwisko'
	$f = Czekaj { $n = Nazwa $G 'grpFilmy'; if ($n -eq 'Filmy aktora (0)') { $n } } 8000
	Oczekuj ($nazw -eq 'KOWALSKI') "w polach: $nazw"
	Oczekuj $f "filmy: $(Nazwa $G 'grpFilmy')"
	"$(Wartosc $G 'txtImie') $nazw; $f"
}

Test 'D1' 'Edycja w siatce (MySqlCommandBuilder) z zamianą na wielkie litery' {
	Ustaw $G 'txtSzukaj' 'KOWALSKI'
	CzekajStatus $G '^Liczba rekordów: 1( |$)' | Out-Null
	KlikId $G 'chkEdycjaSiatki'
	CzekajStatus $G '^Edycja w siatce' | Out-Null
	Klik (Komorka $G 'grdAktorzy' 'JAN')
	[System.Windows.Forms.SendKeys]::SendWait('Janusz{ENTER}')
	Start-Sleep -Milliseconds 500
	KlikId $G 'btnZapiszSiatke'
	$s = CzekajStatus $G '^Zapisano zmiany z siatki \(wierszy: 1\)$'
	$wbazie = Sql "SELECT first_name FROM actor WHERE actor_id = $($script:idJan)"
	Zrzut $G 'test_d1_siatka.png'
	KlikId $G 'chkEdycjaSiatki'
	Oczekuj ($wbazie -eq 'JANUSZ') "w bazie: '$wbazie'"
	"$s; baza: $wbazie"
}

Test 'D6' 'Eksport widocznej listy do CSV' {
	$plik = Join-Path $Wynik 'eksport.csv'
	KlikId $G 'btnEksport'
	$d = Dialog 'Zapisz widoczną listę aktorów'
	Start-Sleep -Milliseconds 1500
	[System.Windows.Forms.SendKeys]::SendWait('^a')
	[System.Windows.Forms.SendKeys]::SendWait($plik)
	Start-Sleep -Milliseconds 300
	[System.Windows.Forms.SendKeys]::SendWait('{ENTER}')
	$s = CzekajStatus $G '^Zapisano listę do pliku eksport\.csv \(wierszy: 1\)$'
	$bajty = [IO.File]::ReadAllBytes($plik)
	$linie = [IO.File]::ReadAllLines($plik, [Text.Encoding]::UTF8)
	Oczekuj ($bajty[0] -eq 0xEF -and $bajty[1] -eq 0xBB) 'brak BOM'
	Oczekuj ($linie[0] -eq 'Id;Imię;Nazwisko;Zmieniono') "nagłówek: $($linie[0])"
	Oczekuj ($linie[1] -match "^$($script:idJan);JANUSZ;KOWALSKI;\d{4}-\d\d-\d\d \d\d:\d\d:\d\d$") "wiersz: $($linie[1])"
	"$s; $($linie -join ' / ')"
}

Test 'D2' 'Filmy aktora: liczba zgodna z bazą' {
	Ustaw $G 'txtSzukaj' 'GUINESS'
	CzekajStatus $G '^Liczba rekordów: 3( |$)' | Out-Null
	Klik (Komorka $G 'grdAktorzy' 'PENELOPE')
	$ile = Sql "SELECT COUNT(*) FROM film_actor WHERE actor_id = 1"
	$f = Czekaj { $n = Nazwa $G 'grpFilmy'; if ($n -eq "Filmy aktora ($ile)") { $n } } 8000
	Oczekuj $f "grupa: $(Nazwa $G 'grpFilmy'), baza: $ile"
	Zrzut $G 'test_d2_filmy.png'
	$f
}

Test 'D7' 'Kategorie: lista, dodanie, błąd 1451 dla Action, usunięcie własnej' {
	KlikId $G 'btnKategorie'
	$script:kategorie = Dialog 'Kategorie (sakila)' 10000
	$K = $script:kategorie
	$s1 = CzekajStatus $K '^Liczba kategorii: 16$'
	Ustaw $K 'txtNazwa' 'Testowa'
	KlikId $K 'btnDodaj'
	$s2 = CzekajStatus $K '^Dodano kategorię \(id = (\d+)\)$'
	$idK = [int]($s2 -replace '\D', '')
	Oczekuj ((Sql "SELECT name FROM category WHERE category_id = $idK") -eq 'Testowa') 'brak w bazie'
	Zrzut $K 'test_d7_kategorie.png'
	Ustaw $K 'txtSzukaj' 'Action'
	CzekajStatus $K '^Liczba kategorii: 1$' | Out-Null
	Klik (Komorka $K 'grdKategorie' 'Action')
	KlikId $K 'btnUsun'
	Przycisk (Dialog 'Potwierdzenie') @('Yes', 'Tak')
	$d = Dialog 'Błąd'
	$t = TrescDialogu $d
	Przycisk $d @('OK')
	Oczekuj ($t -match 'przypisane filmy') "treść: $t"
	Ustaw $K 'txtSzukaj' 'Testowa'
	CzekajStatus $K '^Liczba kategorii: 1$' | Out-Null
	Klik (Komorka $K 'grdKategorie' 'Testowa')
	KlikId $K 'btnUsun'
	Przycisk (Dialog 'Potwierdzenie') @('Yes', 'Tak')
	$s3 = CzekajStatus $K "^Usunięto kategorię \(id = $idK\)$"
	$K.GetCurrentPattern([System.Windows.Automation.WindowPattern]::Pattern).Close()
	$script:kategorie = $null
	Start-Sleep -Milliseconds 500
	"$s1; $s2; 1451: $t; $s3"
}

Test 'zamkniecie' 'Zamknięcie aplikacji' {
	$G.GetCurrentPattern([System.Windows.Automation.WindowPattern]::Pattern).Close()
	Oczekuj ($p.WaitForExit(10000)) 'proces nie zakończył się'
	"kod wyjścia $($p.ExitCode)"
}

Test '10' 'Brak zmiennej LAB_MYSQL_HASLO: czytelny komunikat zamiast awarii' {
	$p2, $script:glowne = Uruchom $null
	$d = Dialog 'Błąd' 20000
	$t = TrescDialogu $d
	ZrzutEkranu 'test10_brak_zmiennej.png'
	Przycisk $d @('OK')
	$s = CzekajStatus $script:glowne '^Operacja nie powiodła się$'
	Oczekuj ($t -match 'Brak zmiennej środowiskowej LAB_MYSQL_HASLO') "treść: $t"
	Oczekuj (-not $p2.HasExited) 'program się zamknął'
	$script:glowne.GetCurrentPattern([System.Windows.Automation.WindowPattern]::Pattern).Close()
	[void]$p2.WaitForExit(10000)
	"$t; $s"
}

Test '1045' 'Złe hasło: komunikat o odmowie dostępu (1045)' {
	$p3, $script:glowne = Uruchom 'zle-haslo'
	$d = Dialog 'Błąd' 20000
	$t = TrescDialogu $d
	Przycisk $d @('OK')
	Oczekuj ($t -match 'Odmowa dostępu') "treść: $t"
	$script:glowne.GetCurrentPattern([System.Windows.Automation.WindowPattern]::Pattern).Close()
	[void]$p3.WaitForExit(10000)
	$t
}

Loguj "== Wynik: zaliczone $($script:zaliczone), błędy $($script:bledy) =="
Get-Process BazaMySQL -ErrorAction SilentlyContinue | Stop-Process -Force
exit $script:bledy
