# Cook to Perfection

**Cook to Perfection** ir C++ valodā izstrādāta teksta gatavošanas spēle, kurā spēlētājam jāpagatavo dažādas receptes, izpildot dažādus gatavošanas soļus.

Spēle darbojas terminālī, izmanto OOP un ārējos teksta failus spēlētāja datu, progresa un recepšu saglabāšanai.

## Spēles mērķis

Spēlētāja uzdevums ir veiksmīgi pabeigt visas trīs receptes un sasniegt pēc iespējas augstāku gatavošanas kvalitāti.

Spēles receptes un spēlētāja progress glabājas atsevišķos teksta failos, tāpēc recepšu saturu var mainīt, nepārveidojot C++ pirmkodu.

## Spēles iespējas

- Spēlētāja profila izveide un ielāde pēc vārda.
- Receptes ar nosaukumu, grūtības pakāpi un vairākiem gatavošanas soļiem.
- Trīs soļu jeb minispēļu veidi:
  - **Atbilžu izvēle:** izvēlies pareizo atbildi no variantiem.
  - **Daudzuma noteikšana:** ievadi prasīto skaitlisko daudzumu.
  - **Laika izaicinājums:** ievadi norādīto vārdu noteiktā laika intervālā.
- Katrai receptei aprēķināts kvalitātes rezultāts procentos.
- Labākā rezultāta un mēģinājumu skaita saglabāšana.
- Recepšu pakāpeniska atbloķēšana.
- **Master Chef** sasniegums par 100% rezultātu visās receptēs.
- Ievades pārbaude: nederīgas izvēles tiek prasītas atkārtoti; skaitļiem pieņem gan punktu, gan komatu kā decimālatdalītāju.

### Rezultāti un recepšu atbloķēšana

Sākumā atbloķēta ir pirmā recepte. Nākamā recepte tiek atbloķēta, ja iepriekšējās receptes labākais rezultāts ir vismaz 50%. Rezultātu aprēķina pēc veiksmīgi izpildīto soļu skaita attiecībā pret visiem receptes soļiem.

- Mazāk par 50% - recepte nav izpildīta pietiekami labi.
- No 50% līdz 99% - recepte ir izpildīta.
- 100% - visi soļi izpildīti pareizi.

Kad katras receptes labākais rezultāts ir 100%, spēlētājs iegūst **Master Chef** sasniegumu.

## Programmas uzbūve

Visa spēles loģika atrodas failā `main.cpp`. Tajā izmantotas vairākas klases:

- `Speletajs` glabā spēlētāja vārdu un Master Chef statusu.
- `Recepte` glabā receptes datus, soļus, atbloķēšanas statusu un rezultātus.
- `Minispeles` īsteno trīs gatavošanas soļu veidus.
- `FailuParvaldnieks` ielādē un saglabā receptes, profilu un progresu.
- `Spele` vada spēles sākšanu, izvēlnes, recepšu izpildi un progresa pārbaudi.

## Projekta faili

- main.cpp
- Makefile
- README.md
- dati/
  - recepsu_dati.txt
  - progress.txt
  - speletajs.txt       # izveidots pēc profila ievadīšanas
- build/
  - cook-to-perfection.exe  # izveidots kompilēšanas laikā

build/ mape un tajā esošais izpildāmais fails ir ģenerēti kompilēšanas faili. `make clean` tos dzēš. Spēlētāja profils un progress ir saglabātie dati.

Spēlē pašlaik iekļautas trīs receptes: pankūkas, cigkofte un kruasāni. Tās un to soļi ir aprakstīti `dati/recepsu_dati.txt`.

## Datu faili

Spēle izmanto mapi `dati/` attiecībā pret pašreizējo darba mapi. Tāpēc palaid spēli no projekta saknes mapes.

| Fails | Saturs |
|---|---|
| `dati/recepsu_dati.txt` | Recepšu nosaukumi, grūtības pakāpes un soļi. Rediģē šo failu, lai mainītu recepšu saturu. |
| `dati/progress.txt` | Katras receptes atbloķēšanas statuss, labākais rezultāts un mēģinājumu skaits. Spēle to atjauno. |
| `dati/speletajs.txt` | Spēlētāja vārds un sasnieguma statuss. Spēle to izveido pēc profila ievadīšanas. |

Ja receptes fails nav atrodams vai tajā nav derīgu recepšu, spēle parāda kļūdu un nesākas. Nederīgas progresa rindas tiek ignorētas.

Saglabāto failu rindas:

- `speletajs.txt: vārds;Master Chef statuss`
- `progress.txt: receptes_ID;atbloķēta;labākais_rezultāts;mēģinājumu_skaits`

### Recepšu faila formāts

Katra recepte sākas ar `R` rindu. Pēc tās seko šīs receptes gatavošanas soļi. Laukus atdala ar `;`, bet atbilžu variantus ar `|`.

| Rindas veids | Formāts | Nozīme |
|-|-|-|
|R| `R;ID;nosaukums;grūtība` | Sāk jaunu recepti. |
|A| `A;jautājums;variants1\|variants2\|variants3;pareizās atbildes numurs` | Atbilžu izvēles solis. Pareizās atbildes numurs sākas ar 1. |
|B| `B;instrukcija;vārds;sekundes;pielaide sekundēs` | Laika izaicinājums. |
|C| `C;jautājums;daudzuma varianti;pareizais daudzums` | Daudzuma noteikšanas solis. Spēlētājs ievada skaitlisko atbildi. |

## Kompilēšana un palaišana

Nepieciešams C++17 atbalstošs kompilators un GNU Make. Windows vidē var izmantot `g++` no MinGW-w64/MSYS2 kopā ar GNU Make.

Lai kompilēt `main.cpp` un izveido `build/cook-to-perfection.exe`:

```sh
make
```
Spēli var kompilēt un palaist ar:

```sh
make run
```

Lai dzēstu tikai kompilēto izpildāmo failu:

```sh
make clean
```

Saglabātais profils un progress pēc `make clean` paliek. 