# ChronosNexus
## Optimizimi autonom i një civilizimi ndërplanetar

Lënda: Dizajn dhe Analizë e Algoritmeve  
Gjuha programuese: C++  
Mjedisi zhvillimor: Visual Studio  
Version Control: Git dhe GitHub  

---

## 1. Përshkrimi i projektit

ChronosNexus është një sistem algoritmik për menaxhimin dhe optimizimin e një civilizimi të shpërndarë në një galaktikë dinamike.

Qëllimi i projektit është të gjenden zgjidhje efikase për transportin ndërmjet planetëve, shpërndarjen e resurseve, planifikimin e misioneve, zhvillimin e kolonive dhe reagimin ndaj ngjarjeve të papritura.

Problemi është ndarë në disa nënprobleme, pasi përdorimi i vetëm një algoritmi nuk është i mjaftueshëm për optimizimin e të gjithë sistemit.

Vëmendje e veçantë i është kushtuar reduktimit të hapësirës së kërkimit, kohës së ekzekutimit dhe konsumit të memories.

## 2. Objektivat e projektit

- Modelimi i galaktikës si graf dinamik me pesha.
- Gjetja e rrugëve optimale sipas disa kritereve.
- Shpërndarja e resurseve të kufizuara.
- Planifikimi i anijeve hapësinore dhe misioneve.
- Optimizimi i infrastrukturës me buxhet të kufizuar.
- Identifikimi i vendimeve të prekura nga ngjarjet dinamike.
- Rillogaritja vetëm e planeve të prekura.
- Parashikimi i mungesave të resurseve.
- Planifikimi proaktiv i furnizimeve.
- Analiza e rrezikut dhe pasigurisë.
- Matja dhe optimizimi i performancës.

## 3. Definimi formal i problemit

Galaktika paraqitet si një graf i orientuar me pesha:

G = (V, E)

Ku:

- V paraqet bashkësinë e planetëve, kolonive dhe stacioneve hapësinore.
- E paraqet bashkësinë e rrugëve ndërmjet lokacioneve.

Çdo rrugë përmban distancën, kohën e udhëtimit, konsumin e karburantit, kapacitetin, rrezikun, besueshmërinë dhe disponueshmërinë.

Gjendja e sistemit përfshin lokacionet, resurset, anijet hapësinore, misionet, infrastrukturën dhe ngjarjet dinamike.

Objektivi është përmirësimi i cilësisë së vendimeve duke respektuar kufizimet fizike dhe kompjuterike të sistemit.

## 4. Supozimet

Gjatë implementimit janë përdorur këto supozime:

- Peshat e rrugëve janë jonegative.
- Rrugët mund të jenë të orientuara.
- Besueshmëria e një rruge valide është në intervalin (0, 1].
- Identifikuesit e lokacioneve janë unikë dhe të njëpasnjëshëm.
- Prodhimi dhe konsumi i resurseve konsiderohen konstantë gjatë intervalit të parashikimit.
- Besueshmëria e kombinuar llogaritet duke supozuar pavarësi ndërmjet dështimeve.
- Anijet kanë kapacitet dhe sasi të kufizuar të karburantit.
- Infrastruktura përzgjidhet brenda një buxheti të caktuar.
- Dataset-et sintetike gjenerohen duke përdorur një seed të përcaktuar.

## 5. Arkitektura e sistemit

Projekti është organizuar në mënyrë modulare, duke ndarë përgjegjësitë në klasa dhe struktura të ndryshme.

| Moduli | Përgjegjësia |
|---|---|
| Galaxy | Menaxhimi i grafit |
| Planet | Modelimi i lokacioneve |
| Route | Modelimi i rrugëve |
| Resource | Modelimi i resurseve |
| Spacecraft | Modelimi i anijeve hapësinore |
| Mission | Modelimi i misioneve |
| RoutePlanner | Gjetja e rrugëve optimale |
| AdvancedRoutePlanner | Optimizimi i kërkimit të rrugëve |
| ResourceAllocator | Shpërndarja e resurseve |
| MissionScheduler | Planifikimi i misioneve |
| ColonyOptimizer | Optimizimi i infrastrukturës |
| EventManager | Menaxhimi i ngjarjeve dinamike |
| IncrementalReplanner | Rillogaritja selektive e rrugëve |
| MissionReplanner | Riplanifikimi i misioneve |
| ResourcePredictor | Parashikimi i mungesave |
| ProactiveSupplyPlanner | Planifikimi proaktiv |
| UncertaintyAnalyzer | Analiza e pasigurisë |
| MetaOptimizer | Menaxhimi i strategjisë dhe buxhetit |
| CivilizationScore | Vlerësimi i cilësisë së planit |
| DatasetGenerator | Gjenerimi i dataset-eve |
| PerformanceBenchmark | Krahasimi i performancës |
| RoutePlannerTests | Testimi i korrektësisë |

## 6. Strukturat e të dhënave

### Adjacency List

Grafi ruhet përmes listave të fqinjësisë.

Kjo strukturë është zgjedhur në vend të matricës së fqinjësisë për shkak të konsumit më të vogël të memories në grafe me numër relativisht të vogël të lidhjeve për nyje.

- Adjacency Matrix: O(V²)
- Adjacency List: O(V + E)

### Priority Queue

Përdoret gjatë algoritmit Dijkstra për përzgjedhjen e nyjës me koston më të vogël.

### Vector

Përdoret për ruajtjen e planetëve, rrugëve, misioneve, anijeve dhe rezultateve.

### Unordered Map dhe Unordered Set

Përdoren për indeksimin e planeve sipas identifikuesve të rrugëve dhe identifikimin efikas të planeve të prekura nga ngjarjet dinamike.

## 7. Planifikimi i rrugëve

### 7.1 Multi-Objective Dijkstra

Algoritmi Dijkstra është përshtatur për të marrë parasysh disa kritere njëkohësisht.

Funksioni i kostos për një rrugë është:

C(e) = wd × D + wf × F + wt × T + wr × R + wrel × (-ln(P))

Ku:

- D = Distanca
- F = Konsumi i karburantit
- T = Koha e udhëtimit
- R = Rreziku
- P = Besueshmëria
- w = Peshat përkatëse të kritereve

Përdorimi i logaritmit negativ mundëson që besueshmëria e shumë rrugëve të trajtohet si një kosto additive.

Kostoja totale e një shtegu është shuma e kostove të rrugëve që e përbëjnë atë.

Peshat mund të ndryshojnë sipas qëllimit të misionit. Për shembull, një mision emergjent mund t'i japë rëndësi më të madhe kohës dhe rrezikut.


### Korrektësia

Meqenëse kostot e rrugëve valide janë jonegative, kur një nyje përzgjidhet me distancën minimale dhe përpunohet përfundimisht, nuk ekziston një shteg tjetër me kosto më të vogël drejt saj.

Prandaj algoritmi gjen shtegun me koston minimale sipas funksionit të përcaktuar, nëse kërkimi përfundon pa ndërprerje nga buxheti.

Optimizimi është optimal për kombinimin e peshave të zgjedhura, jo domosdoshmërisht për të gjitha objektivat individuale.

## 8. Bidirectional Dijkstra

Për dataset-et e mëdha është implementuar edhe kërkimi dykahësh.

Në vend që kërkimi të fillojë vetëm nga burimi, algoritmi zhvillon dy kërkime:

- Nga burimi drejt destinacionit.
- Nga destinacioni drejt burimit, duke përdorur grafin e kundërt.

Gjatë kërkimit ruhet kostoja më e mirë e një shtegu të plotë të identifikuar.

Kërkimi përfundon kur kufiri i poshtëm i kostove të dy kërkimeve nuk mund ta përmirësojë zgjidhjen aktuale.


### Avantazhet

- Redukton numrin e nyjeve të eksploruara.
- Përmirëson kohën e kërkimit në dataset-et e testuara.
- Ruan optimalitetin e kostos për pesha jonegative.

Ndërtimi i grafit të kundërt kërkon kohë dhe memorie shtesë. Përfitimi është më i madh kur grafi përdoret për shumë kërkime.

## 9. Shpërndarja e resurseve

ResourceAllocator përdor një qasje Greedy për shpërndarjen e resurseve të kufizuara.

Për çdo lokacion identifikohen:

Surplus = max(0, Quantity - MinimumRequired)

Deficit = max(0, MinimumRequired - Quantity)

Resurset e tepërta përdoren për të mbuluar mungesat në lokacionet e tjera, duke marrë parasysh rëndësinë dhe koston e transportit.

## 10. Planifikimi i misioneve

MissionScheduler kombinon Priority Scheduling me Greedy Optimization.

Misionet renditen sipas prioritetit dhe afatit të përfundimit.

Për çdo mision shqyrtohen anijet e mundshme duke kontrolluar:

- Lokacionin aktual.
- Disponueshmërinë.
- Kapacitetin e ngarkesës.
- Sasinë e karburantit.
- Shpejtësinë.
- Besueshmërinë.
- Kapacitetin e rrugëve.
- Afatin e misionit.


## 11. Optimizimi i zhvillimit të kolonive

Problemi i përzgjedhjes së infrastrukturës modelohet si 0/1 Knapsack Problem.

Çdo objekt infrastrukture ka një kosto dhe një përfitim.

Objektivi është:

    Maximize Σ benefit[i] × x[i]

Me kufizimet:

    Σ cost[i] × x[i] <= Budget
    x[i] ∈ {0, 1}

Përfitimi përfshin ndikimin në resurse, popullsi, energji dhe rëndësi strategjike, duke marrë parasysh edhe kohën e ndërtimit.

### Dynamic Programming

    DP[i][b] = DP[i-1][b]

    Nëse cost[i] <= b:
        DP[i][b] = max(
            DP[i-1][b],
            benefit[i] + DP[i-1][b-cost[i]]
        )

Për çdo objekt shqyrtohen dy mundësi: përzgjedhja ose mospërzgjedhja e tij.

Duke përdorur rezultatet optimale të nënproblemeve, gjendet kombinimi me përfitimin maksimal brenda buxhetit, sipas modelit të përcaktuar.

## 12. Menaxhimi i ngjarjeve dinamike

EventManager mbështet ngjarje të ndryshme, duke përfshirë:

- Bllokimin e rrugëve.
- Kolapsin e wormholes.
- Sulmet pirate.
- Shkatërrimin e anijeve.
- Kërkesat emergjente për resurse.
- Zvogëlimin e prodhimit.
- Zbulimin e kolonive të reja.
- Rritjen e popullsisë.
- Mungesën e resurseve.
- Gjenerimin e misioneve me prioritet të lartë.
- Rritjen e rrezikut të rrugëve.
- Defektet mekanike të anijeve.

Ngjarjet përditësojnë gjendjen përkatëse të sistemit.

## 13. Incremental dhe Hybrid Replanning

Një nga optimizimet kryesore të projektit është kombinimi i indeksimit të rrugëve me rillogaritjen selektive dhe Bidirectional Dijkstra.

Në vend që pas çdo ngjarjeje të rillogariten të gjitha planet, identifikohen vetëm planet që përdorin rrugën e prekur.

Për këtë qëllim përdoret një indeks:

Route ID -> Set of affected route plans


### Argumenti i korrektësisë

Në rastin e bllokimit të një rruge, një shteg optimal që nuk e përdor atë rrugë mbetet valid dhe optimal, nëse kostot e tjera nuk ndryshojnë.

Prandaj nuk është e nevojshme të rillogariten planet e paprekura.

Ky argument vlen edhe për rritjen e kostos së një rruge që nuk përdoret nga shtegu aktual.

Nuk vlen përgjithësisht për uljen e kostove ose hapjen e rrugëve të reja, pasi këto mund të krijojnë shtigje më të mira edhe për planet e paprekura drejtpërdrejt.

## 14. Parashikimi i mungesave

ResourcePredictor analizon sasinë aktuale, prodhimin dhe konsumin e resurseve.

Ndryshimi neto ditor llogaritet si:

NetChange = Production - Consumption

Sasia e parashikuar pas t ditësh:

Q(t) = Q(0) + NetChange × t

Kur konsumi është më i madh se prodhimi, koha e përafërt deri në shterimin e resursit është:

DaysUntilDepletion = Quantity / (Consumption - Production)

Për pragun minimal përdoret diferenca ndërmjet sasisë aktuale dhe minimumit të kërkuar.

ProactiveSupplyPlanner përdor këto parashikime për të krijuar misione furnizimi përpara mungesave të parashikuara, kur ekzistojnë resurse dhe anije të disponueshme.

## 15. Analiza e pasigurisë

UncertaintyAnalyzer vlerëson besueshmërinë dhe rrezikun e misioneve.

Duke supozuar pavarësi ndërmjet dështimeve:

RouteReliability = P1 × P2 × ... × Pk

MissionReliability = SpacecraftReliability × RouteReliability

FailureProbability = 1 - MissionReliability

Gjithashtu analizohen koha e pritshme e udhëtimit dhe intervali i mundshëm i saj.

Këto rezultate janë vlerësime të modelit dhe jo probabilitete të kalibruara nga të dhëna reale.

## 16. Meta Optimization dhe buxheti kompjuterik

MetaOptimizer përdoret për përzgjedhjen e strategjisë së kërkimit dhe monitorimin e resurseve kompjuterike.

Monitorohen:

- Koha e ekzekutimit.
- Numri i nyjeve të eksploruara.
- Numri i kërkimeve.
- Konsumi i memories.
- Tejkalimi i buxhetit.

Për dataset-et e mëdha përdoret kërkimi dykahësh kur plotësohen kushtet e strategjisë adaptive.

Konfigurimi demonstrues përdor një kufi kohor prej 5000 ms, një kufi prej 1,000,000 nyjesh dhe një buxhet memorieje prej 512 MiB.

Kontrollet e buxhetit janë periodike dhe nuk përbëjnë garanci absolute për të gjithë programin.

Benchmark-et ekzekutohen veçmas nga buxheti i përbashkët i planifikimit demonstrues.

## 17. Civilization Score

Për vlerësimin e cilësisë së planit është implementuar një funksion matematikor që kombinon indikatorët pozitivë dhe penalizimet.

Të gjithë indikatorët normalizohen në intervalin [0, 1].

### Indikatorët pozitivë

| Indikatori | Pesha |
|---|---:|
| Mbijetesa e popullsisë | 30 |
| Siguria e resurseve | 25 |
| Zhvillimi ekonomik | 10 |
| Progresi shkencor | 10 |
| Zgjerimi territorial | 5 |
| Suksesi i misioneve | 20 |
| **Gjithsej** | **100** |

### Indikatorët negativë

| Indikatori | Pesha |
|---|---:|
| Kostoja e transportit | 10 |
| Humbja e resurseve | 10 |
| Dështimi i misioneve | 15 |
| Rreziku | 15 |
| Konsumi i energjisë | 5 |
| Kostoja kompjuterike | 5 |
| **Gjithsej** | **60** |

### Formula matematikore

    PositiveScore =
        30 × PopulationSurvival +
        25 × ResourceSecurity +
        10 × EconomicGrowth +
        10 × ScientificProgress +
         5 × TerritorialExpansion +
        20 × MissionSuccess

    PenaltyScore =
        10 × TransportationCost +
        10 × ResourceWaste +
        15 × MissionFailures +
        15 × Risk +
         5 × EnergyConsumption +
         5 × ComputationalCost

    CivilizationScore = PositiveScore - PenaltyScore

Objektivi është maksimizimi i CivilizationScore.

Me peshat fillestare, kufijtë teorikë të formulës janë nga -60 deri në 100. Jo çdo kombinim i indikatorëve është domosdoshmërisht i realizueshëm.

### Arsyetimi i përzgjedhjes së peshave

Mbijetesa e popullsisë ka peshën më të lartë (30), pasi ruajtja e popullsisë është objektivi kryesor i civilizimit.

Siguria e resurseve ka peshën 25, sepse mungesa e resurseve esenciale ndikon drejtpërdrejt në qëndrueshmërinë e civilizimit.

Suksesi i misioneve ka peshën 20, pasi realizimi i misioneve është i rëndësishëm për furnizimin dhe funksionimin e sistemit.

Zhvillimi ekonomik dhe progresi shkencor kanë peshën 10, ndërsa zgjerimi territorial ka peshën 5, duke i dhënë përparësi stabilitetit përpara zgjerimit.

Dështimi i misioneve dhe rreziku kanë penalizimet më të larta (15), për të favorizuar vendime më të sigurta dhe më të besueshme.

Kostoja e transportit dhe humbja e resurseve penalizohen me peshën 10.

Konsumi i energjisë dhe kostoja kompjuterike penalizohen me peshën 5, për të nxitur efikasitetin pa i dhënë përparësi performancës kompjuterike ndaj mbijetesës së popullsisë.

Peshat janë parametra të konfigurueshëm në strukturën CivilizationWeights. Ato përfaqësojnë prioritete të modelit dhe nuk janë përcaktuar përmes optimizimit statistikor.

### Validimi

Funksioni weightedValue kontrollon që:

- Indikatorët të jenë numra të fundëm në intervalin [0, 1].
- Peshat të jenë numra të fundëm dhe jonegativë.
- Vlerat e pavlefshme të trajtohen përmes invalid_argument.

### Rezultati eksperimental

Në një ekzekutim të konfigurimit demonstrues është arritur:

| Indikatori | Rezultati |
|---|---:|
| Civilization Score | 36.3107 |
| Mbijetesa e vlerësuar e popullsisë | 99.9913% |
| Misionet e planifikuara | 2 |
| Misionet e paplanifikuara | 1 |
| Ngarkesa e planifikuar | 600 |
| Konsumi i planifikuar i karburantit | 55 |
| Kostoja e planifikuar e transportit | 73 |
| Rreziku mesatar i vlerësuar i dështimit | 23.97% |

Rezultati mund të ndryshojë ndërmjet ekzekutimeve, pasi kostoja kompjuterike ndikohet nga koha e ekzekutimit.

Indikatorët përfaqësojnë vlerësimin e planit dhe jo rezultatet e një simulimi të plotë fizik. Misionet e planifikuara nuk konsiderohen automatikisht misione të përfunduara.

### Kompleksiteti

- Time Complexity: O(1)
- Space Complexity: O(1)

Vetë funksioni i llogaritjes së CivilizationScore përpunon një numër konstant indikatorësh. Përgatitja e indikatorëve nga modulet e tjera ka kompleksitet të veçantë.


## 18. Analiza e kompleksitetit

Shënimet:

- V: Numri i nyjeve.
- E: Numri i rrugëve.
- P: Numri i planeve të rrugëtimit.
- A: Numri i planeve të prekura.
- L: Numri maksimal i rrugëve në një plan.
- M: Numri i misioneve.
- S: Numri i anijeve.
- F: Numri i objekteve infrastrukturore.
- B: Buxheti i ndërtimit.
- R: Numri total i regjistrimeve të resurseve.
- K: Numri i çifteve furnizues-konsumator që shqyrtohen.

| Algoritmi | Time Complexity | Space Complexity |
|---|---|---|
| Adjacency List | O(V + E) ndërtimi | O(V + E) |
| Dijkstra me lazy priority queue | O((V + E) log(V + E)) | O(V + E) |
| Bidirectional Dijkstra | O((V + E) log(V + E)) worst-case | O(V + E) |
| Reverse Graph | O(V + E) | O(V + E) |
| Full Replanning | O(P × (V + E) log(V + E)) | O(V + E + P × L) |
| Selective Replanning | O(P × L + A × (V + E) log(V + E)) | O(V + E + P × L) |
| Indexed Replanning | O(A log A + A × (L + (V + E) log(V + E))) | O(V + E + P × L) |
| Index Construction | O(P × L), mesatarisht | O(P × L) |
| Resource Allocation | O(R log R + K × (V + E) log(V + E)) | O(R + V + E + K × L), kufi i sipërm |
| Mission Scheduling | O(M log M + M × ((V + E) log(V + E) + S + L)) | O(V + E + M × L + S + M) |
| 0/1 Knapsack | O(F × B) | O(F × B) për tabelën 2D |
| Resource Prediction | O(R), pa renditje | O(R) |

Kompleksitetet e indeksimit bazohen në performancën mesatare të strukturave hash.

Bidirectional Dijkstra nuk e ndryshon domosdoshmërisht kompleksitetin asimptotik në rastin më të keq, por mund ta zvogëlojë ndjeshëm numrin e nyjeve të eksploruara në praktikë.

Në rastin më të keq, një ngjarje mund t'i prekë të gjitha planet, pra A = P. Në këtë rast avantazhi i rillogaritjes selektive zvogëlohet.

## 19. Problemet NP-hard

Optimizimi i përgjithshëm i civilizimit përmban nënprobleme të vështira kompjuterike.

0/1 Knapsack është një problem NP-hard në formën e optimizimit. Zgjidhja me Dynamic Programming është pseudo-polinomiale në raport me buxhetin numerik.

Planifikimi i përgjithshëm i misioneve me kapacitete, afate, disponueshmëri dhe kufizime të tjera përmban variante NP-hard të problemeve të scheduling.

Për këtë arsye janë kombinuar algoritmet ekzakte me qasje heuristike.

- Dijkstra përdoret për optimizimin ekzakt të kostos së rrugës.
- Dynamic Programming përdoret për përzgjedhjen e infrastrukturës.
- Greedy përdoret për shpërndarjen e resurseve dhe planifikimin e misioneve.
- Incremental Replanning përdoret për shmangien e llogaritjeve të panevojshme.

Nuk pretendohet optimalitet global për të gjithë sistemin.

## 20. Reduktimi i hapësirës së kërkimit

Teknikat kryesore të optimizimit janë:

1. Përdorimi i adjacency list në vend të adjacency matrix.
2. Përzgjedhja efikase e nyjeve përmes priority queue.
3. Ndërprerja e kërkimit kur arrihet destinacioni.
4. Shmangia e hyrjeve të vjetruara në priority queue.
5. Përjashtimi i rrugëve të padisponueshme.
6. Kërkimi dykahësh.
7. Indeksimi i planeve sipas rrugëve.
8. Rillogaritja vetëm e planeve të prekura.
9. Përjashtimi i anijeve që nuk plotësojnë kufizimet.
10. Kontrolli i buxhetit kompjuterik.

## 21. Metodologjia eksperimentale

Testimet janë realizuar në Windows, duke përdorur Visual Studio dhe konfigurimin Release x64.

Janë përdorur katër madhësi të dataset-eve sintetike.

| Dataset | Planetë | Rrugë | Plane rrugëtimi |
|---|---:|---:|---:|
| Small | 100 | 500 | 50 |
| Medium | 1,000 | 10,000 | 500 |
| Large | 10,000 | 100,000 | 5,000 |
| Extreme | 100,000 | 1,000,000 | 50,000 |

Për krahasimin e Dijkstra dhe Bidirectional Dijkstra janë përdorur të njëjtat kërkesa brenda secilit eksperiment.

Në Small janë krahasuar 50 plane, ndërsa në Medium, Large dhe Extreme janë krahasuar nga 100 plane.

Matjet janë rezultate të ekzekutimeve të kryera dhe mund të ndryshojnë sipas pajisjes dhe ngarkesës së sistemit.

## 22. Rezultatet eksperimentale

### Gjenerimi dhe planifikimi

| Dataset | Generation (ms) | Planning (ms) | Plane të suksesshme |
|---|---:|---:|---:|
| Small | 1.2142 | 7.799 | 50/50 |
| Medium | 19.138 | 83.5321 | 500/500 |
| Large | 134.309 | 2001.1 | 5000/5000 |
| Extreme | 1432.74 | 80322.8 | 50000/50000 |

### Krahasimi i algoritmeve

| Dataset | Dijkstra (ms) | Bidirectional (ms) | Speedup |
|---|---:|---:|---:|
| Small | 3.3487 | 2.516 | 1.33x |
| Medium | 72.8571 | 15.6153 | 4.67x |
| Large | 419.174 | 29.299 | 14.31x |
| Extreme | 5148.26 | 180.774 | 28.48x |

Kohët e kërkimit nuk përfshijnë ndërtimin e grafit të kundërt.

### Nyjet e eksploruara

| Dataset | Standard | Bidirectional | Reduktimi |
|---|---:|---:|---:|
| Small | 2389 | 702 | 70.62% |
| Medium | 49988 | 4273 | 91.45% |
| Large | 485783 | 14254 | 97.07% |
| Extreme | 4539096 | 42866 | 99.06% |

Reduktimi llogaritet sipas formulës:

Reduction = (1 - OptimizedNodes / StandardNodes) × 100

### Paraqitja grafike e përshpejtimit

    Small     █                    1.33x
    Medium    ███                  4.67x
    Large     ██████████          14.31x
    Extreme   ████████████████████ 28.48x

### Paraqitja grafike e reduktimit të nyjeve

    Small     ██████████████       70.62%
    Medium    ██████████████████   91.45%
    Large     ███████████████████  97.07%
    Extreme   ████████████████████ 99.06%

Rezultatet e kostos dhe arritshmërisë janë përputhur në të gjitha kërkesat e krahasuara.

## 23. Dynamic Replanning Benchmark

Në dataset-in Extreme është simuluar bllokimi i një rruge.

- Numri total i planeve: 50,000
- Numri i planeve të prekura: 1
- Full Dijkstra baseline: 100 plane

### Krahasimi në 100 plane

| Metoda | Koha (ms) |
|---|---:|
| Full Replanning | 5208.9584 |
| Indexed Replanning | 94.4564 |
| Hybrid Replanning | 2.6255 |

### Krahasimi në 50,000 plane

| Metoda | Koha (ms) |
|---|---:|
| Selective Replanning | 97.9318 |
| Indexed Replanning | 94.2753 |
| Hybrid Replanning | 2.9313 |

### Kostoja e ndërtimit

| Operacioni | Koha (ms) |
|---|---:|
| Index Construction | 322.5437 |
| Reverse Graph Construction | 284.5505 |
| Indexed Total with Construction | 416.8190 |
| Hybrid Total with Construction | 610.0255 |

Hybrid Replanning rezultoi 32.16 herë më i shpejtë se Indexed Replanning gjatë përditësimit të dataset-it komplet, pa përfshirë ndërtimin fillestar të indekseve.

Në mostrën prej 100 planesh, Hybrid Replanning rezultoi 1983.99 herë më i shpejtë se Full Replanning.

Ky përfitim lidhet me faktin se vetëm një plan ishte prekur nga ngjarja.

Nuk pretendohet se i njëjti përshpejtim arrihet kur preken shumë plane njëkohësisht.

Rezultatet e validimit:

- Results match: YES
- Hybrid results match: YES

Validimi kundrejt Full Dijkstra është kryer në mostrën prej 100 planesh.

## 24. Analiza e memories

Gjatë testimit është monitoruar memoria maksimale e procesit.

| Dataset | Peak Process Memory |
|---|---:|
| Small | 3.69531 MiB |
| Extreme | 422.484 MiB |

Konsumi i matur gjatë eksperimentit Extreme ishte nën kufirin e konfiguruar prej 512 MiB.

Testi me buxhet të kufizuar të memories ka përfunduar me sukses.

Këto matje nuk garantojnë se çdo dataset tjetër do të mbetet brenda të njëjtit kufi.

## 25. Testimi i korrektësisë

Janë realizuar testet e mëposhtme për Route Planner:

| Testi | Rezultati |
|---|---|
| Same planet | PASSED |
| Unreachable destination | PASSED |
| Directed routes | PASSED |
| Blocked route | PASSED |
| Invalid endpoints | PASSED |
| Invalid weights | PASSED |
| Zero-cost routes | PASSED |
| Multiple optimal paths | PASSED |
| Multi-objective cost | PASSED |
| Path reconstruction | PASSED |

Rezultati përfundimtar: 10/10 teste të kaluara.

Gjithashtu janë testuar:

- Gjenerimi i katër dataset-eve.
- Përputhja e algoritmeve të rrugëtimit.
- Incremental dhe Hybrid Replanning.
- Kufizimet kompjuterike.
- Rrugëtimi ndërmjet planetëve, kolonive dhe stacioneve hapësinore.

## 26. Analiza e shkallëzueshmërisë

Rezultatet tregojnë se përfitimi nga Bidirectional Dijkstra është rritur me rritjen e madhësisë së dataset-eve të testuara.

Përshpejtimi është rritur nga 1.33x në Small deri në 28.48x në Extreme.

Reduktimi i nyjeve të eksploruara ka arritur 99.06% në eksperimentin Extreme.

Kjo tregon rëndësinë e reduktimit të hapësirës së kërkimit në grafe të mëdha.

Indeksimi dhe kërkimi dykahësh kërkojnë përgatitje fillestare, por mund të jenë veçanërisht të dobishëm kur sistemi përpunon shumë kërkesa dhe ngjarje dinamike.

## 27. Udhëzimet për ekzekutim

### Kërkesat

- Windows.
- Visual Studio me Desktop Development with C++.
- Git, nëse projekti shkarkohet përmes repository.

### Ekzekutimi

1. Shkarko ose klono repository.
2. Hap ChronosNexus.slnx në Visual Studio.
3. Përzgjidh konfigurimin Release.
4. Përzgjidh platformën x64.
5. Ekzekuto Build Solution.
6. Ekzekuto programin me Ctrl + F5.

### Ndryshimi i dataset-it

Në ChronosNexus.cpp gjendet konfigurimi:

    DatasetGenerator::getConfiguration(
        DatasetSize::Small
    );

Madhësia mund të ndryshohet në:

- DatasetSize::Small
- DatasetSize::Medium
- DatasetSize::Large
- DatasetSize::Extreme

Konfigurimi fillestar është Small për ekzekutim të shpejtë.

Dataset-i Extreme kërkon më shumë kohë dhe memorie.

## 28. Kufizimet e implementimit

Pavarësisht optimizimeve dhe rezultateve të arritura, sistemi ka disa kufizime:

- Algoritmet Greedy nuk garantojnë optimalitet global.
- Parashikimi supozon prodhim dhe konsum konstant.
- Analiza probabilistike përdor supozime të thjeshtuara.
- Indekset kërkojnë memorie dhe kohë shtesë për ndërtim.
- Ndryshimet strukturore të grafit mund të kërkojnë rindërtimin e indekseve.
- Rillogaritja selektive mund të humbasë avantazhin kur preken shumë plane.
- Benchmark-et e mëdha testojnë kryesisht rrugëtimin dhe jo simulimin e plotë të misioneve.
- Dërgesat reale dhe përfundimi fizik i misioneve nuk simulohen plotësisht.
- Civilization Score përdor indikatorë të vlerësuar të planit.
- Planet pending nuk duhet të ekzekutohen pa u rivlerësuar.
- Kontrollet e buxhetit janë periodike dhe nuk mbulojnë në mënyrë absolute çdo komponent.
- Numërimi i kandidatëve dhe gjendjeve nuk është implementuar në të gjitha modulet.
- Testimi eksperimental nuk përfshin çdo skenar të mundshëm të rastit më të keq.
- Nuk është demonstruar një simulim i plotë me input të jashtëm të panjohur për të gjithë komponentët.

## 29. Përfundimi

ChronosNexus demonstron kombinimin e disa teknikave algoritmike për zgjidhjen e një problemi kompleks optimizimi.

Përdorimi i Graph Algorithms, Greedy Algorithms, Dynamic Programming, Priority Scheduling dhe Incremental Replanning mundëson ndarjen e problemit në nënprobleme më të menaxhueshme.

Rezultatet eksperimentale tregojnë se reduktimi i hapësirës së kërkimit mund të sjellë përmirësime të konsiderueshme të performancës.

Në dataset-in Extreme janë gjeneruar me sukses 50,000 plane rrugëtimi në një graf me 100,000 planetë dhe 1,000,000 rrugë.

Bidirectional Dijkstra ka arritur reduktim prej 99.06% të nyjeve të eksploruara dhe përshpejtim prej 28.48x në kërkesat e krahasuara.

Kombinimi i indeksimit me kërkimin dykahësh ka përmirësuar gjithashtu performancën e rillogaritjes pas bllokimit të një rruge.

Projekti demonstron rëndësinë e përzgjedhjes së algoritmeve, strukturave të përshtatshme të të dhënave, analizës së kompleksitetit dhe validimit eksperimental.

## 30. Referencat

- Cormen, Leiserson, Rivest, Stein — Introduction to Algorithms.
- Dijkstra, E. W. — A Note on Two Problems in Connexion with Graphs, 1959.
- Dokumentacioni i C++ Standard Library:
  https://en.cppreference.com/
- Microsoft Learn — Visual C++ Documentation:
  https://learn.microsoft.com/en-us/cpp/
