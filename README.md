# Cook to Perfection

**Cook to Perfection** ir C++ valodā izstrādāta teksta gatavošanas spēle, kurā spēlētājam jāpagatavo 3 dažādas receptes, izpildot dažādus gatavošanas soļus.

Spēle darbojas terminālī, izmanto OOP un ārējos teksta failus spēlētāja datu, progresa un recepšu saglabāšanai.

## Spēles mērķis

Spēlētāja uzdevums ir veiksmīgi pabeigt visas trīs receptes un sasniegt pēc iespējas augstāku gatavošanas kvalitāti.

Spēlē ir trīs grūtības pakāpes:

- **Viegla:** pirmā recepte, kas sākumā ir atbloķēta.
- **Vidēja:** tiek atbloķēta, pabeidzot pirmo recepti ar vismaz 50% kvalitāti.
- **Grūta:** tiek atbloķēta, pabeidzot otro recepti ar vismaz 50% kvalitāti.

Pēc visu recepšu atbloķēšanas spēlētājs var brīvi izvēlēties jebkuru no tām.
Ja visas receptes tiek pabeigtas ar 100% kvalitāti, spēlētājs iegūst īpašu **Master Chef** sasniegumu!

## Spēles iespējas

- Spēlētāja profila izveide ar vārdu un dzimuma izvēli.
- Trīs receptes ar atšķirīgu grūtības pakāpi.
- Trīs dažādi minispēļu veidi:
    - Pareizās atbildes izvēle.
    - Laika izaicinājums.
    - Sastāvdaļu daudzuma noteikšana.
- Recepšu kvalitātes procentu aprēķināšana.
- Recepšu atbloķēšanas sistēma.
- Labāko rezultātu un mēģinājumu skaita saglabāšana.
- Master Chef sasniegums.
- Automātiska spēlētāja progresa saglabāšana un ielādēšana.

## Datu saglabāšana

Spēle izmanto trīs ārējos teksta failus:

|Fails|Saturs|
|---|---|
|`speletajs.txt`|Spēlētāja profils un sasniegumi|
|`progress.txt`|Recepšu progress un statistika|
|`recepsu_dati.txt`|Recepšu informācija un gatavošanas soļi|

Recepšu informāciju iespējams mainīt tieši teksta failā, neveicot izmaiņas C++ pirmkodā vai pārkompilēšanu.
Spēle apstrādā arī trūkstošus vai bojātus datu failus.

## Izmantotās tehnoloģijas

- C++
- Objektorientētā programmēšana (OOP)
- C++ standarta bibliotēkas:
  - `iostream`
  - `fstream`
  - `string`
  - `vector`

## Palaišana

### Prasības

- C++ kompilators (piemēram, g++).
- C++17 vai jaunāks standarts.

## Sasniegums

Vai spēsi pagatavot visas receptes ar precizitāti?
Sasniedz 100% katrā receptē un kļūsti par **Master Chef**!