# get_next_line

*Projet réalisé dans le cadre du cursus 42 par msingh.*

Une fonction qui renvoie la ligne suivante d'un descripteur de fichier à chaque appel :

```c
char	*get_next_line(int fd);
```

Elle marche sur un fichier, l'entrée standard ou un pipe, quel que soit le `BUFFER_SIZE` choisi à la compilation. La ligne renvoyée contient le `\n` final s'il existe. La fonction renvoie `NULL` en fin de fichier ou en cas d'erreur.

## Compilation

Le projet ne contient pas de Makefile : la fonction est faite pour être intégrée à un autre programme.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
# bonus (plusieurs fd en même temps)
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

Exemple d'utilisation :

```c
int		fd = open("fichier.txt", O_RDONLY);
char	*line;

while ((line = get_next_line(fd)))
{
	printf("%s", line);
	free(line);
}
close(fd);
```

## Fonctionnement

Le seul état conservé entre deux appels est un **buffer statique** `buffer[BUFFER_SIZE + 1]`. Il contient ce qui a été lu après le dernier `\n` renvoyé.

1. **Décalage du reste** : si le buffer contient déjà un `\n`, tout ce qui suit est ramené au début du buffer. C'est le début de la ligne suivante.
2. **Lecture** (`ft_search`) : on copie le reste dans une chaîne de travail `sta`, puis on appelle `read()` par blocs de `BUFFER_SIZE` en concaténant (`ft_join`) jusqu'à trouver un `\n` ou atteindre la fin du fichier.
3. **Extraction** (`ft_str`) : on alloue et renvoie la ligne jusqu'au `\n` inclus. La chaîne de travail est libérée.
4. En cas d'erreur de `read()`, le buffer est vidé et la fonction renvoie `NULL`.

### Fichiers

| Fichier | Contenu |
|---|---|
| `get_next_line.c` | `get_next_line`, lecture et extraction de la ligne |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strdup` |
| `get_next_line.h` | prototypes et `BUFFER_SIZE` par défaut |
| `*_bonus.*` | même logique avec un buffer par descripteur |

### Bonus

La version bonus utilise un tableau de buffers statiques `buffer[FD][BUFFER_SIZE + 1]`, indexé par le numéro de descripteur. On peut ainsi lire en alternance plusieurs fichiers sans mélanger leurs lignes. Les descripteurs hors limites sont refusés.

## Tests

La sortie a été comparée octet par octet à `cat` sur un fichier vide, une ligne vide seule, des lignes vides consécutives, un fichier sans `\n` final et un fichier de 200 Ko. Tailles de buffer testées : 1, 3, 42 et 10 000 000, en version normale et bonus. Valgrind ne signale aucune fuite.
