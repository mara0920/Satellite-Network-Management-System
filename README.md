/*Nedelcu Daria - Mara 311CD*/

        sateliti.h

- este biblioteca programului
- aici am definit structurile


        main.c

- este meniul programului
- deschide fisierele de input si output
- apelez functii in functie de cerinta


        memory.c

- contine functiile care aloca si dealoca memoria pentru program


        task1.c

- pentru a creea arborele am hotarat sa sortez descrescator vectorul de sateliti minHeap
- astefel ultimele doua elemente din minHeap o sa formeze mereu cate un satelit de legatura
- in main apelez functia mergeMinHeap pana cand in aceasta are un singur element (adica chiar arborele dorit)
- pentru a printa acest arbore m-am ajutat de algoritmii de la cozi facuti la laboratoare


        task2.c

- pentru acest task am parcurs codurile si arborele simultan pentru a ajunge la rezultatul dorit
- m-am folosit de while-uri pentru acest lucru
- conditiile de la while consider ca sunt destuk de clare:
   -> while (strlen(line) > 0)  - cat timp avem caractere in line
                                - cat timp avem miscari in codificare
   -> while (satellite->left != NULL && strlen(line) > 0)
                                - cat timp nu am ajuns la frunza SI
                                mai avem miscari de facut in functie de cod
- if (satellite->left == NULL) {
        fprintf(out, "%s ", satellite->name);
    }
    -> cum nu stim daca toate codificarile sunt bune ne asiguram ca afisam un satelit (funza), nu unul de legatura


        task3.c

- task-ul 3 este procesul task-ului 2
- abordarea pentru prima functia a fost similara cu cea de la task-ul anterior
- pentru a rezolva acest task m-am bazat pe recursivitate
- am incercat si in comentarii sa explic procesul functiei recursive


        task4.c

- m-am ajutat de functiile folosite anterior pentru a afla codul fiecarui satelit citit
- am stocat fiecare cod in vector
- am calculat lungimea minima a codurilor pentru a avea inca o forma de verificare
- am parcurs apoi codul comun pentru a determina parintele
- codul comun e oricare cod luat cu lungimea comuna
