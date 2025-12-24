
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

#ifdef _WIN32
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif

// Turkce'ye ozel kucultme (I/İ/ı/i problemi icin)
static wchar_t tolower_tr(wchar_t ch) {
    if (ch == L'I') return L'ı';   // Latin Capital I -> dotless i
    if (ch == L'İ') return L'i';   // Latin Capital I with dot -> i
    return towlower(ch);
}

static int turkceHarfMi(wchar_t ch) {
    // ASCII harfler + Türkçe harfler
    if ((ch >= L'a' && ch <= L'z') || (ch >= L'A' && ch <= L'Z')) return 1;

    switch (ch) {
        case L'ç': case L'Ç':
        case L'ğ': case L'Ğ':
        case L'ı': case L'İ':
        case L'ö': case L'Ö':
        case L'ş': case L'Ş':
        case L'ü': case L'Ü':
            return 1;
        default:
            return 0;
    }
}

int main(void) {
#ifdef _WIN32
    // Konsol UTF-8
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // MSVC'de wide I/O'yu UTF-8 moduna al (konsoldan Türkçe giriş/çıkış için)
    _setmode(_fileno(stdin),  _O_U8TEXT);
    _setmode(_fileno(stdout), _O_U8TEXT);
    _setmode(_fileno(stderr), _O_U8TEXT);
#endif

    // Locale'ı UTF-8 yap (Windows'ta en güvenlisi ".UTF8")
    setlocale(LC_ALL, ".UTF8");

    wchar_t cumle[1000];
    static int frekans[65536] = {0};  // BMP aralığı için yeterli
    FILE *dosya;
    wint_t ch;

    // 1) Konsoldan cümle al
    wprintf(L"Lutfen bir cumle yaziniz:\n");
    if (!fgetws(cumle, (int)(sizeof(cumle) / sizeof(wchar_t)), stdin)) {
        wprintf(L"Hata: Giris okunamadi!\n");
        return 1;
    }

    // 2) mektup.txt'ye UTF-8 kaydet
    dosya = _wfopen(L"mektup.txt", L"w, ccs=UTF-8");
    if (!dosya) {
        wprintf(L"Hata: mektup.txt olusturulamadi!\n");
        return 1;
    }
    fputws(cumle, dosya);
    fclose(dosya);

    wprintf(L"\nCumleniz 'mektup.txt' dosyasina kaydedildi.\n");

    // 3) Dosyayı aç, harfleri say
    dosya = _wfopen(L"mektup.txt", L"r, ccs=UTF-8");
    if (!dosya) {
        wprintf(L"Hata: mektup.txt okunurken hata olustu!\n");
        return 1;
    }

    while ((ch = fgetwc(dosya)) != WEOF) {
        wchar_t wc = (wchar_t)ch;

        // Türkçe kuralıyla küçült
        wc = tolower_tr(wc);

        // Harf ise say
        if (turkceHarfMi(wc)) {
            frekans[(unsigned int)wc]++;
        }
    }
    fclose(dosya);

    // 4) Sonuçları ekrana + frekans.txt'ye yaz
    FILE *cikis = _wfopen(L"frekans.txt", L"w, ccs=UTF-8");
    if (!cikis) {
        wprintf(L"Hata: frekans.txt olusturulamadi! (Ekrana yazmaya devam ediyorum)\n");
    }

    wprintf(L"\n--- Harf Frekans Sonuclari ---\n");
    if (cikis) fwprintf(cikis, L"--- Harf Frekans Sonuclari ---\n");

    for (int i = 0; i < 65536; i++) {
        if (frekans[i] > 0) {
            wprintf(L"%lc : %d tane\n", (wchar_t)i, frekans[i]);
            if (cikis) fwprintf(cikis, L"%lc : %d\n", (wchar_t)i, frekans[i]);
        }
    }

    if (cikis) fclose(cikis);
    wprintf(L"\nAnaliz tamamlandi. Detaylar 'frekans.txt' dosyasinda.\n");

    return 0;
}
