#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <time.h>    //Para o deltaTime de Execução
#include <stdbool.h> //Boleano de Execução
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
    #define kbhit_nonblock() _kbhit()
    #define getch_nonblock() _getch()
    #define sleep_ms(ms) Sleep(ms)
#else
    #include <termios.h>
    #include <fcntl.h>
    #define sleep_ms(ms) usleep(ms * 1000)

    int kbhit_nonblock() {
        struct termios oldt, newt;
        int ch, oldf;
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
        fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
        ch = getchar();
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        if (ch != EOF) { ungetc(ch, stdin); return 1; }
        return 0;
    }

    char getch_nonblock() { return getchar(); }
#endif


//Utils

/**
 * @param _values Valor para extrair a parte decimal
 */
double getDecimal(double _values){
    return _values - (int)_values;
}

/**
 * @param timeInSeconds Tempo em segundos
 * @param buffer Buffer para armazenar o tempo formatado
 */
void formatTime(double timeInSeconds, char *buffer) {
    int totalSeconds = (int)timeInSeconds;
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    sprintf(buffer, "%d:%02d", minutes, seconds);
}

/**
 * @param str String para converter
 */
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower((unsigned char)str[i]);
}

/**
 * @description Limpa o terminal
 */
void clearTerminal() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

//Cores Terminal
enum CustomColors{
    RESET,
    RED,
    GREEN,
    YELLOW,
    BLUE,
    CYAN,
    MAGENTA,
    WHITE
};

/**
 * @param _color Cor personalizada do terminal
 */
void setColor(enum CustomColors _color) {
    const char* Textcolor;
    switch(_color) {
        case RESET:
            Textcolor = "\033[0m";   // Reset
            break;
        case RED:
            Textcolor = "\033[31m";  // Vermelho
            break;
        case GREEN:
            Textcolor = "\033[32m";  // Verde
            break;
        case YELLOW:
            Textcolor = "\033[33m";  // Amarelo
            break;
        case BLUE:
            Textcolor = "\033[34m";  // Azul
            break;
        case MAGENTA:
            Textcolor = "\033[35m";  // Magenta
            break;
        case CYAN:
            Textcolor = "\033[36m";  // Ciano
            break;
        case WHITE:
            Textcolor = "\033[37m";  // Branco
            break;
        default:
            Textcolor = "\033[0m";   // Reset padrão
            break;
    }

    printf("%s", Textcolor);
}

//Variavies Gerais
enum Genres {
    POP,
    ROCK,
    HIPHOP,
    CLASSICAL,
    JAZZ,
    ELECTRONIC,
    FUNK,
    CLASSIC
};

/**
 * @param _genre Genero musical
S */
void PrintGenres(enum Genres _genre) {
    switch(_genre) {
        case POP:
            printf("Pop");
            break;
        case ROCK:
            printf("Rock");
            break;
        case HIPHOP:
            printf("HipHop");
            break;
        case CLASSICAL:
            printf("Classical");
            break;
        case JAZZ:
            printf("Jazz");
            break;
        case ELECTRONIC:
            printf("Electronic");
            break;
        case FUNK:
            printf("Funk");
            break;
        case CLASSIC:
            printf("Classic");
            break;
        default:
            printf("Deconhecido");
            break;
    }
}

//Music

typedef struct {
    char MusicName[150];
    char ArtistName[100];
    enum Genres Genre[50];
    double MusicDuration;
} Music;

/**
 * @param M Struct Music
 */
void printMusic(Music M){
    int choice;  

    printf("\n=====/");        
    setColor(BLUE); printf(" DETALHES DA MUSICA "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Nome da Musica: "); 
        setColor(BLUE); printf("%s\n", M.MusicName); setColor(RESET);
    printf("Nome do Artista: "); 
        setColor(BLUE); printf("%s\n", M.ArtistName); setColor(RESET);
    printf("Genero: ");        
        setColor(BLUE); PrintGenres(M.Genre[0]); setColor(RESET);
    
    char durationStr[10];
    formatTime(M.MusicDuration, durationStr);
    printf("\nDuracao: %s\n", durationStr);

    setColor(YELLOW); printf("\n0. "); setColor(RESET);
    printf("Voltar\n");

    scanf("%d", &choice);

    if(choice == 0){
        return;
    } else {
        printMusic(M);
    }
}

/**
 * @param M Ponteiro para a struct Music
 * @param _MusicName Nome da musica
 * @param _ArtistName Nome do artista
 * @param _Genre Genero musical
 * @param _MusicDuration Duracao da musica
 */
void initMusic(Music *M, const char *_MusicName, const char *_ArtistName, enum Genres *_Genre, double _MusicDuration){
    strcpy(M->MusicName, _MusicName);
    strcpy(M->ArtistName, _ArtistName);
    for(int i = 0; i < 50; i++){
        M->Genre[i] = _Genre[i];
        if(_Genre[i] == -1){
            break;
        }
    }
    M->MusicDuration = _MusicDuration;
}

typedef struct {
    Music *music;    
    int top;
    int capacity;
} MusicLib;

/**
 * @param ML Ponteiro para a struct MusicLib
 */
void initMusicLib(MusicLib *ML){
    ML->top = -1;
    ML->capacity = 20;
    ML->music = malloc(ML->capacity * sizeof(Music));
    if(!ML->music){
        printf("Erro ao alocar memoria para a biblioteca de musicas\n");
        exit(1);
    }
}

/**
 * @param ML Ponteiro para a struct MusicLib
 * @param M Struct Music
 */
void addMusicToLib(MusicLib *ML, Music M){
    if(ML->top + 1 >= ML->capacity){
        ML->capacity *= 2;
        ML->music = realloc(ML->music, ML->capacity * sizeof(Music));
        if(!ML->music){
            printf("Erro ao realocar memoria para a biblioteca de musicas\n");
            exit(1);
        }
    }
    ML->music[++ML->top] = M;
}

/**
 * @param ML Ponteiro para a struct MusicLib
 * @param index Indice da musica a ser removida (-1 para mostrar menu de selecao)
 */
void RemoveMusicFromLib(MusicLib *ML, int index){
    // Se index é -1, mostra o menu de seleção
    if(index == -1) {
        if(ML->top < 0) {
            setColor(RED);
            printf("Nao ha musicas na biblioteca para remover.\n");
            setColor(RESET);
            printf("Pressione Enter para continuar...");
            getchar(); 
            getchar(); 
            return;
        }

        int choice;
        printf("\n=====/");        
        setColor(BLUE); printf(" REMOVER MUSICA DA BIBLIOTECA "); setColor(RESET);
        printf("\\=====\n\n");

        // Mostra todas as músicas
        for(int i = 0; i <= ML->top; i++){
            setColor(RED); printf("%d. ", i+1); setColor(RESET);
            printf("%s - %s (", ML->music[i].MusicName, ML->music[i].ArtistName);
            PrintGenres(ML->music[i].Genre[0]);
            printf(")\n");
        }

        setColor(YELLOW); printf("\n0. "); setColor(RESET);
        printf("Cancelar\n");

        printf("\nEscolha a musica para remover: ");
        scanf("%d", &choice);

        if(choice == 0) {
            return; // Cancela a operação
        } else if(choice < 1 || choice > ML->top + 1) {
            setColor(RED);
            printf("Escolha invalida! Tente novamente.\n");
            setColor(RESET);
            printf("Pressione Enter para continuar...");
            getchar(); 
            getchar(); 
            return;
        } else {
            // Chama recursivamente com o índice correto (choice-1)
            RemoveMusicFromLib(ML, choice - 1);
            return;
        }
    }

    // Validação do índice
    if(index < 0 || index > ML->top) {
        setColor(RED);
        printf("Indice de musica invalido.\n");
        setColor(RESET);
        return;
    }

    // Remove a música deslocando os elementos
    for(int i = index; i < ML->top; i++){
        ML->music[i] = ML->music[i + 1];
    }

    ML->top--;

    setColor(GREEN);
    printf("Musica removida com sucesso da biblioteca.\n");
    setColor(RESET);
    
    printf("Pressione Enter para continuar...");
    getchar(); 
    getchar(); 
}

/**
 * @param MS_LIB Ponteiro para a struct MusicLib
 */
void CreateForm_MS_LIB(MusicLib *MS_LIB){
    char MusicName[150];
    char ArtistName[100];
    enum Genres Genre[50];
    double MusicDuration;

    printf("\n=====/");        
    setColor(BLUE); printf(" CADASTRAR MUSICA NA BIBLIOTECA "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Nome da Musica: ");
    getchar();

    fgets(MusicName, 150, stdin);
    MusicName[strcspn(MusicName, "\n")] = 0;

    printf("Nome do Artista: ");
    fgets(ArtistName, 100, stdin);
    ArtistName[strcspn(ArtistName, "\n")] = 0;

    printf("Genero: ");
    for(int i = 0; i < 50; i++){
        printf("Digite o genero %d (ou -1 para sair): ", i+1);
        scanf("%d", (int*)&Genre[i]);
        if(Genre[i] == -1){
            break;
        }
    }

    printf("Duracao (em minutos): ");
    scanf("%lf", &MusicDuration);

    Music newMusic;
    initMusic(&newMusic, MusicName, ArtistName, Genre, MusicDuration);
    addMusicToLib(MS_LIB, newMusic);
}

/**
 * @param MS_LIB Ponteiro para a struct MusicLib
 */
void printMusicInLib(MusicLib *MS_LIB){
    int choice, i;

    printf("\n=====/");        
    setColor(BLUE); printf(" BIBLIOTECA DE MUSICAS "); setColor(RESET);
    printf("\\=====\n\n");

    for(i = 0; i <= MS_LIB->top; i++){
        setColor(RED); printf("%d. ", i+1); setColor(RESET);
        printf("%s - %s (", MS_LIB->music[i].MusicName, MS_LIB->music[i].ArtistName);
        PrintGenres(MS_LIB->music[i].Genre[0]);
        printf(")\n");
    }

    setColor(YELLOW); printf("\n0. "); setColor(RESET);
    printf("Voltar\n");

    scanf("%d", &choice);

    if(choice == 0){
        return;
    } else if(choice < 1 || choice > MS_LIB->top + 1){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        printMusicInLib(MS_LIB);
    } else {
        printMusic(MS_LIB->music[choice-1]);
        printMusicInLib(MS_LIB);
    }
}

/**
 * @param MS_LIB Ponteiro para a struct MusicLib    
 */
void SearchMusicInLib(MusicLib *MS_LIB) {
    int i;
    int found = 0;
    char _MusicName[150];
    char loweredInput[150];
    char loweredName[150];

    printf("\n=====/");
    setColor(BLUE); printf(" BUSCAR MUSICA NA BIBLIOTECA "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Digite o nome que deseja buscar: ");
    getchar(); 
    fgets(_MusicName, sizeof(_MusicName), stdin);
    _MusicName[strcspn(_MusicName, "\n")] = 0; 
    
    strcpy(loweredInput, _MusicName);
    toLowerCase(loweredInput);

    for (i = 0; i <= MS_LIB->top; i++) {        
        strcpy(loweredName, MS_LIB->music[i].MusicName);
        toLowerCase(loweredName);
        
        if (strstr(loweredName, loweredInput)) {
            printf("Musica encontrada:\n");
            printMusic(MS_LIB->music[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Nenhuma musica correspondente encontrada na biblioteca.\n");
    }
}

//Playlists

typedef struct {
    char name[100];
    Music *Music;
    int qty;
    int capacity;
    int currentIndex;
} Playlist;

/**
 * @param _Playlist Ponteiro para a struct Playlist
 * @param _PlaylistName Nome da playlist
 */
void initPlaylist(Playlist *_Playlist, const char *_PlaylistName){
    _Playlist->qty      = 0;     
    _Playlist->capacity = 2;
    _Playlist->currentIndex = -1;
    strcpy(_Playlist->name, _PlaylistName);
    _Playlist->Music    = (Music *) malloc(_Playlist->capacity * sizeof(Music));

    if(!_Playlist->Music){
        printf("Erro ao alocar memoria para a playlist\n");
        exit(1);
    }
}

/**
 * @param _Playlist Ponteiro para a struct Playlist
 * @param M Struct Music
 */
void addMusicToPlaylist(Playlist *_Playlist, Music M){
    bool Exists = false;

    for(int i = 0; i < _Playlist->qty; i++){
        if(strcmp(_Playlist->Music[i].MusicName, M.MusicName) == 0){
            Exists = true;
            break;
        }
    }

    if(Exists){  
        setColor(RED); printf("Musica ja existe na playlist!\n"); setColor(RESET);
    } else {
        if(_Playlist->qty >= _Playlist->capacity){
            _Playlist->capacity *= 2;
            _Playlist->Music = realloc(_Playlist->Music, _Playlist->capacity * sizeof(Music));
            if(!_Playlist->Music){
                printf("Erro ao realocar memoria para a playlist\n");
                exit(1);
            }
        }
        _Playlist->Music[_Playlist->qty++] = M;
        printf("Musica %s adicionada a playlist %s\n", M.MusicName, _Playlist->name);   
    }    
}

/**
 * @param _Playlist Ponteiro para a struct Playlist
 */
void removeMusicFromPlaylist(Playlist *_Playlist){
    int choice, i;

    printf("\n=====/");        
    setColor(BLUE); printf(" REMOVER MUSICA DA PLAYLIST "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Removendo musica da playlist: %s\n\n", _Playlist->name);

    for(i = 0; i < _Playlist->qty; i++){
        setColor(RED); printf("%d. ", i+1); setColor(RESET);
        printf("%s - %s (", _Playlist->Music[i].MusicName, _Playlist->Music[i].ArtistName);
        PrintGenres(_Playlist->Music[i].Genre[0]);
        printf(")\n");
    }

    setColor(YELLOW); printf("\n0. "); setColor(RESET);
    printf("Cancelar\n");

    scanf("%d", &choice);

    if(choice == 0){
        return;
    } else if(choice < 1 || choice > _Playlist->qty){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        removeMusicFromPlaylist(_Playlist);
    } else {
        for(i = choice - 1; i < _Playlist->qty - 1; i++){
            _Playlist->Music[i] = _Playlist->Music[i + 1];
        }
        _Playlist->qty--;
        printf("Musica removida da playlist!\n");
        printf("Pressione Enter para continuar...");
        getchar(); // Limpa o buffer
        getchar(); // Espera o usuário pressionar Enter
    }
}

/**
 * @param MS_LIB Ponteiro para a struct MusicLib
 * @param playlist Ponteiro para a struct Playlist
 */
void addMusicFromLibToPlaylist(MusicLib *MS_LIB, Playlist *playlist){
    int choice, i;

    printf("\n=====/");        
    setColor(BLUE); printf(" SELECIONAR MUSICA DA BIBLIOTECA "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Adicionando musica para a playlist: %s\n\n", playlist->name);

    for(i = 0; i <= MS_LIB->top; i++){
        setColor(RED); printf("%d. ", i+1); setColor(RESET);
        printf("%s - %s (", MS_LIB->music[i].MusicName, MS_LIB->music[i].ArtistName);
        PrintGenres(MS_LIB->music[i].Genre[0]);
        printf(")\n");
    }

    setColor(YELLOW); printf("\n0. "); setColor(RESET);
    printf("Cancelar\n");

    scanf("%d", &choice);

    if(choice == 0){
        return;
    } else if(choice < 1 || choice > MS_LIB->top + 1){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        addMusicFromLibToPlaylist(MS_LIB, playlist);
    } else {
        addMusicToPlaylist(playlist, MS_LIB->music[choice-1]);
        printf("Pressione Enter para continuar...");
        getchar(); // Limpa o buffer
        getchar(); // Espera o usuário pressionar Enter
    }
}

/**
 * @param PL Struct Playlist
 */
void printPlaylistBasic(Playlist PL){
    printf("Playlist: %s\n", PL.name);
    printf("Quantidade de musicas: %d\n", PL.qty);
}

/**
 * @description Mostra o menu de playlists e retorna a escolha do usuário
 */
int PlaylistMenu(){
    int choice;

    printf("\n=====/");
    setColor(BLUE); printf(" MENU DE PLAYLIST "); setColor(RESET);
    printf("\\=====\n\n");

    setColor(MAGENTA); printf("1. "); setColor(RESET);
        printf("Adicionar musica\n");
    
    setColor(MAGENTA); printf("2. "); setColor(RESET);
        printf("Remover musica\n");

    setColor(MAGENTA); printf("3. "); setColor(RESET);    
        printf("Mostrar musicas\n");

    setColor(MAGENTA); printf("0. "); setColor(RESET);    
        printf("Voltar\n");
        
    scanf("%d", &choice);    

    if( choice < 0 || choice > 3){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        return PlaylistMenu();
    }

    return choice;
}

/**
 * @param PL Ponteiro para a struct Playlist
 * @param ML Ponteiro para a struct MusicLib
 * @param choice Escolha do menu
 */
void playlistMenuContext(Playlist *PL, MusicLib *ML, int choice){
    clearTerminal();

    switch(choice){
        case 1:
            addMusicFromLibToPlaylist(ML, PL);
            break;
        case 2:
            removeMusicFromPlaylist(PL);
            break;
        case 3:            
            for(int i = 0; i < PL->qty; i++){
                printf("%d. %s\n", i+1, PL->Music[i].MusicName);
            }
            break;
        case 0:
            return;
        default:            
            printf("Escolha invalida! Tente novamente.\n");
            break;
    }

    playlistMenuContext(PL, ML, PlaylistMenu());

}

//Music Player

typedef struct {
    Music *music;
    int top;
    int capacity;
} MusicHistory;

typedef struct {
    Music *music;
    int front;
    int rear;
    int capacity;
    int size;
    int manuallyAddedCount; // Contador de músicas adicionadas manualmente
} MusicQueue;

typedef struct {
    MusicHistory *history;
    MusicQueue   *queue;

    Playlist *playlists;    
    int       playlistCount;
    int       playlistCapacity;
    int       currentPlaylist;
    int       isPlaying;
    double    current;
    int       pause;
    int       shuffle;  // Para aleatorizar
} MusicPlayer;

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void initMusicPlayer(MusicPlayer *MP){
    MP->currentPlaylist = -1;
    MP->isPlaying = 0;
    MP->playlistCount = 0;
    MP->playlistCapacity = 4;
    MP->current = 0.0;
    MP->pause = 0;
    MP->shuffle = 0;

    MP->playlists = malloc(MP->playlistCapacity * sizeof(Playlist));
    if(!MP->playlists){
        setColor(RED); printf("Erro ao alocar memoria para as playlists\n"); setColor(RESET);
        exit(1);
    }

    // Inicializar histórico
    MP->history = malloc(sizeof(MusicHistory));
    if(!MP->history){
        setColor(RED); printf("Erro ao alocar memoria para o historico de musicas\n"); setColor(RESET);
        exit(1);
    }
    MP->history->capacity = 50;
    MP->history->top = -1;
    MP->history->music = malloc(MP->history->capacity * sizeof(Music));
    if(!MP->history->music){
        setColor(RED); printf("Erro ao alocar memoria para o historico de musicas\n"); setColor(RESET);
        exit(1);
    }

    // Inicializar fila
    MP->queue = malloc(sizeof(MusicQueue));
    if(!MP->queue){
        setColor(RED); printf("Erro ao alocar memoria para a fila de musicas\n"); setColor(RESET);
        exit(1);
    }
    MP->queue->capacity = 100;
    MP->queue->front = 0;
    MP->queue->rear = -1;
    MP->queue->size = 0;
    MP->queue->manuallyAddedCount = 0;
    MP->queue->music = malloc(MP->queue->capacity * sizeof(Music));
    if(!MP->queue->music){
        setColor(RED); printf("Erro ao alocar memoria para a fila de musicas\n"); setColor(RESET);
        exit(1);
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void addToHistory(MusicPlayer *MP, Music music) {
    if(MP->history->top + 1 >= MP->history->capacity) {
        MP->history->capacity *= 2;
        MP->history->music = realloc(MP->history->music, MP->history->capacity * sizeof(Music));
        if(!MP->history->music) {
            setColor(RED); printf("Erro ao realocar memoria para o historico\n"); setColor(RESET);
            exit(1);
        }
    }
    MP->history->music[++MP->history->top] = music;
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
Music* getFromHistory(MusicPlayer *MP) {
    if(MP->history->top < 0) return NULL;
    return &MP->history->music[MP->history->top--];
}

/** 
 * @param MP Ponteiro para a struct MusicPlayer
 * @param music Música a ser adicionada
 * @param isManual true se adicionada manualmente, false se automática da playlist
 */
void addToQueue(MusicPlayer *MP, Music music) {
    if(MP->queue->size >= MP->queue->capacity) {
        MP->queue->capacity *= 2;
        MP->queue->music = realloc(MP->queue->music, MP->queue->capacity * sizeof(Music));
        if(!MP->queue->music) {
            setColor(RED); printf("Erro ao realocar memoria para a fila\n"); setColor(RESET);
            exit(1);
        }
    }
    MP->queue->rear = (MP->queue->rear + 1) % MP->queue->capacity;
    MP->queue->music[MP->queue->rear] = music;
    MP->queue->size++;
}

/** 
 * @param MP Ponteiro para a struct MusicPlayer
 * @param music Música a ser adicionada manualmente
 */
void addToQueueManually(MusicPlayer *MP, Music music) {
    addToQueue(MP, music);
    MP->queue->manuallyAddedCount++;
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
Music* getFromQueue(MusicPlayer *MP) {
    if(MP->queue->size <= 0) return NULL;
    Music *music = &MP->queue->music[MP->queue->front];
    MP->queue->front = (MP->queue->front + 1) % MP->queue->capacity;
    MP->queue->size--;
    
    // Se ainda há músicas manuais, decrementar contador
    if(MP->queue->manuallyAddedCount > 0) {
        MP->queue->manuallyAddedCount--;
    }
    
    return music;
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void reorganizeQueue(MusicPlayer *MP) {
    if(MP->currentPlaylist < 0 || MP->currentPlaylist >= MP->playlistCount) return;
    
    Playlist *currentPL = &MP->playlists[MP->currentPlaylist];
        
    Music *manuallyAdded = NULL;
    int manualCount = MP->queue->manuallyAddedCount;
    
    if(manualCount > 0) {
        manuallyAdded = malloc(manualCount * sizeof(Music));
        int current = MP->queue->front;
        for(int i = 0; i < manualCount; i++) {
            manuallyAdded[i] = MP->queue->music[current];
            current = (current + 1) % MP->queue->capacity;
        }
    }
        
    MP->queue->front = 0;
    MP->queue->rear = -1;
    MP->queue->size = 0;
    MP->queue->manuallyAddedCount = 0;    
    
    if(manuallyAdded != NULL) {
        for(int i = 0; i < manualCount; i++) {
            addToQueueManually(MP, manuallyAdded[i]);
        }
        free(manuallyAdded);
    }
        
    if(MP->shuffle) {        
        int *indices = malloc(currentPL->qty * sizeof(int));
        for(int i = 0; i < currentPL->qty; i++) {
            indices[i] = i;
        }
                
        for(int i = currentPL->qty - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            int temp = indices[i];
            indices[i] = indices[j];
            indices[j] = temp;
        }
                
        for(int i = 0; i < currentPL->qty; i++) {
            if(indices[i] != currentPL->currentIndex) {
                addToQueue(MP, currentPL->Music[indices[i]]);
            }
        }
        
        free(indices);
    } else {        
        for(int i = currentPL->currentIndex + 1; i < currentPL->qty; i++) {
            addToQueue(MP, currentPL->Music[i]);
        }        
        for(int i = 0; i < currentPL->currentIndex; i++) {
            addToQueue(MP, currentPL->Music[i]);
        }
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void toggleShuffle(MusicPlayer *MP) {
    MP->shuffle = !MP->shuffle;
        
    if(MP->currentPlaylist >= 0 && MP->currentPlaylist < MP->playlistCount) {
        reorganizeQueue(MP);
    }
    
    if(MP->shuffle) {
        setColor(MAGENTA); 
        printf("Modo aleatorio ATIVADO! Fila reorganizada.\n"); 
        setColor(RESET);
    } else {
        setColor(GREEN); 
        printf("Modo aleatorio DESATIVADO! Fila em ordem normal.\n"); 
        setColor(RESET);
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void nextMusic(MusicPlayer *MP) {
    if(MP->currentPlaylist < 0 || MP->currentPlaylist >= MP->playlistCount) return;
    
    Playlist *currentPL = &MP->playlists[MP->currentPlaylist];
    
    // Adicionar música atual ao histórico somente se tiver tocado um pouco
    if(currentPL->currentIndex >= 0 && currentPL->currentIndex < currentPL->qty && MP->current > 0.1) {
        addToHistory(MP, currentPL->Music[currentPL->currentIndex]);
    }
    
    // Resetar tempo sempre que mudar música
    MP->current = 0.0;
    
    // Sempre usar a fila organizada
    Music *queuedMusic = getFromQueue(MP);
    if(queuedMusic != NULL) {
        // Encontrar essa música na playlist atual e mudar o índice
        for(int i = 0; i < currentPL->qty; i++) {
            if(strcmp(currentPL->Music[i].MusicName, queuedMusic->MusicName) == 0 &&
               strcmp(currentPL->Music[i].ArtistName, queuedMusic->ArtistName) == 0) {
                currentPL->currentIndex = i;
                return;
            }
        }
    }
    
    // Se fila vazia, reorganizar e tentar novamente
    if(MP->queue->size == 0) {
        reorganizeQueue(MP);
        Music *nextQueuedMusic = getFromQueue(MP);
        if(nextQueuedMusic != NULL) {
            for(int i = 0; i < currentPL->qty; i++) {
                if(strcmp(currentPL->Music[i].MusicName, nextQueuedMusic->MusicName) == 0 &&
                   strcmp(currentPL->Music[i].ArtistName, nextQueuedMusic->ArtistName) == 0) {
                    currentPL->currentIndex = i;
                    return;
                }
            }
        }
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void previousMusic(MusicPlayer *MP) {
    if(MP->currentPlaylist < 0 || MP->currentPlaylist >= MP->playlistCount) return;
    
    Playlist *currentPL = &MP->playlists[MP->currentPlaylist];
        
    MP->current = 0.0;
        
    Music *historyMusic = getFromHistory(MP);
    if(historyMusic != NULL) {    
        for(int i = 0; i < currentPL->qty; i++) {
            if(strcmp(currentPL->Music[i].MusicName, historyMusic->MusicName) == 0 &&
               strcmp(currentPL->Music[i].ArtistName, historyMusic->ArtistName) == 0) {
                currentPL->currentIndex = i;
                return;
            }
        }
    }
    
    if(currentPL->currentIndex > 0) {
        currentPL->currentIndex--;
    } else {
        currentPL->currentIndex = currentPL->qty - 1;
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void showCurrentPlaylistDetails(MusicPlayer *MP) {
    if(MP->currentPlaylist < 0 || MP->currentPlaylist >= MP->playlistCount) {
        setColor(RED); printf("Nenhuma playlist ativa!\n"); setColor(RESET);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    Playlist *currentPL = &MP->playlists[MP->currentPlaylist];
    
    printf("\033[H\033[J");
    printf("\n=====/");        
    setColor(BLUE); printf(" DETALHES DA PLAYLIST ATUAL "); setColor(RESET);
    printf("\\=====\n\n");
    
    printf("Nome: %s\n", currentPL->name);
    printf("Quantidade de musicas: %d\n", currentPL->qty);
    printf("Musica atual: %d\n\n", currentPL->currentIndex + 1);
    
    for(int i = 0; i < currentPL->qty; i++) {
        if(i == currentPL->currentIndex) {
            setColor(GREEN); printf("-> ");
        } else {
            printf("  ");
        }
        printf("%d. %s - %s\n", i+1, currentPL->Music[i].MusicName, currentPL->Music[i].ArtistName);
        if(i == currentPL->currentIndex) {
            setColor(RESET);
        }
    }
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void showQueue(MusicPlayer *MP) {
    printf("\033[H\033[J");
    printf("\n=====/");        
    setColor(BLUE); printf(" FILA DE REPRODUCAO "); setColor(RESET);
    printf("\\=====\n\n");
    
    if(MP->currentPlaylist < 0 || MP->currentPlaylist >= MP->playlistCount) {
        setColor(RED); printf("Nenhuma playlist ativa!\n"); setColor(RESET);
        printf("\nPressione Enter para continuar...");
        getchar();
        return;
    }
    
    Playlist *currentPL = &MP->playlists[MP->currentPlaylist];
    
    // Mostrar informações da playlist atual
    printf("Playlist: %s ", currentPL->name);
    if(MP->shuffle) {
        setColor(MAGENTA); printf("[MODO ALEATORIO]"); setColor(RESET);
    } else {
        setColor(BLUE); printf("[MODO NORMAL]"); setColor(RESET);
    }
    printf("\n\n");
    
    // Mostrar próximas músicas de forma simples
    printf("Proximas musicas na fila:\n");
    if(MP->queue->size > 0) {
        int current = MP->queue->front;
        for(int i = 0; i < MP->queue->size && i < 15; i++) {
            printf("%d. %s - %s\n", i+1, 
                   MP->queue->music[current].MusicName, 
                   MP->queue->music[current].ArtistName);
            current = (current + 1) % MP->queue->capacity;
        }
        if(MP->queue->size > 15) {
            printf("... e mais %d musicas\n", MP->queue->size - 15);
        }
    } else {
        setColor(YELLOW); 
        printf("Fila vazia! Pressione 'S' para reorganizar.\n"); 
        setColor(RESET);
    }
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 * @param ML Ponteiro para a struct MusicLib
 */
void addMusicToQueueFromLibrary(MusicPlayer *MP, MusicLib *ML) {
    printf("\033[H\033[J");
    printf("\n=====/");        
    setColor(BLUE); printf(" ADICIONAR MUSICA A FILA "); setColor(RESET);
    printf("\\=====\n\n");
    
    if(ML->top < 0) {
        setColor(RED); printf("Biblioteca vazia!\n"); setColor(RESET);
        printf("Pressione Enter para continuar...");
        getchar();
        return;
    }
    
    printf("Musicas disponiveis:\n\n");
    
    for(int i = 0; i <= ML->top; i++) {
        printf("%d. %s - %s (", i+1, ML->music[i].MusicName, ML->music[i].ArtistName);
        PrintGenres(ML->music[i].Genre[0]);
        printf(")\n");
    }
    
    printf("\n0. Cancelar\n");
    printf("Escolha a musica: ");
    
    int choice;
    scanf("%d", &choice);
    
    if(choice == 0) {
        return;
    } else if(choice < 1 || choice > ML->top + 1) {
        setColor(RED); printf("Escolha invalida!\n"); setColor(RESET);
        printf("Pressione Enter para continuar...");
        while(getchar() != '\n');
        getchar();
        return;
    }
        
    addToQueueManually(MP, ML->music[choice - 1]);
    
    setColor(GREEN); 
    printf("'%s' adicionada a fila!\n", ML->music[choice - 1].MusicName);
    setColor(RESET);
    printf("Pressione Enter para continuar...");
    while(getchar() != '\n');
    getchar();
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void showHistory(MusicPlayer *MP) {
    printf("\033[H\033[J");
    printf("\n=====/");        
    setColor(BLUE); printf(" HISTORICO DE REPRODUCAO "); setColor(RESET);
    printf("\\=====\n\n");
    
    if(MP->history->top < 0) {
        setColor(YELLOW); printf("Historico vazio!\n"); setColor(RESET);
    } else {
        printf("Musicas no historico: %d\n\n", MP->history->top + 1);
        for(int i = MP->history->top; i >= 0; i--) {
            printf("%d. %s - %s\n", MP->history->top - i + 1, 
                   MP->history->music[i].MusicName, 
                   MP->history->music[i].ArtistName);
        }
    }
    
    printf("\nPressione Enter para continuar...");
    getchar();
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 * @param playlist Struct Playlist para adicionar
 */
void addPlaylistToPlayer(MusicPlayer *MP, Playlist playlist){
    if(MP->playlistCount >= MP->playlistCapacity){
        MP->playlistCapacity *= 2;
        MP->playlists = realloc(MP->playlists, MP->playlistCapacity * sizeof(Playlist));
        if(!MP->playlists){
            printf("Erro ao realocar memoria para as playlists\n");
            exit(1);
        }
    }    
    MP->playlists[MP->playlistCount++] = playlist;
    printf("Playlist '%s' adicionada ao player!\n", playlist.name);
}

/**
 * @param _Playlist Struct Playlist
 */
void printPlaylistDetails(MusicPlayer *MP, Playlist _Playlist){
    int i, Choice;

    printf("\nPlaylist: %s\n", _Playlist.name);
    printf("Quantidade de musicas: %d\n\n", _Playlist.qty);
    setColor(GREEN); printf("Musicas:\n"); setColor(RESET);

    for(i = 0; i < _Playlist.qty; i++){
        printf("%d. %s\n", i+1, _Playlist.Music[i].MusicName);
    }

    printf("\n");
    setColor(CYAN); printf("Opcoes de reproducao:\n"); setColor(RESET);
    setColor(YELLOW); printf("999. "); setColor(RESET); printf("Tocar playlist em modo ALEATORIO\n");
    setColor(YELLOW); printf("0. "); setColor(RESET); printf("Voltar\n");

    scanf("%d", &Choice);

    if(Choice == 0){
        //TODO: Analisar Depois
        return;
    } else if(Choice == 999){
        // Modo aleatório - começar do primeiro e ativar shuffle
        for(i = 0; i < MP->playlistCount; i++){
            if(strcmp(MP->playlists[i].name, _Playlist.name) == 0){
                MP->currentPlaylist = i;
                MP->playlists[i].currentIndex = 0; // Começar do primeiro
                MP->current = 0.0;  // Resetar tempo atual
                MP->pause = 0;      // Despausar
                MP->shuffle = 1;    // Ativar modo aleatório
                reorganizeQueue(MP); // Reorganizar fila em modo aleatório
                break;
            }
        }
        MP->isPlaying = 1;
        setColor(GREEN); 
        printf("Modo aleatorio ativado! Fila reorganizada em ordem aleatoria.\n"); 
        setColor(RESET);
        printf("Pressione Enter para continuar...");
        getchar();
        getchar();
    } else if(Choice < 1 || Choice > _Playlist.qty){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        printPlaylistDetails(MP, _Playlist);
    } else {
        // Modo normal - música específica
        for(i = 0; i < MP->playlistCount; i++){
            if(strcmp(MP->playlists[i].name, _Playlist.name) == 0){
                MP->currentPlaylist = i;
                MP->playlists[i].currentIndex = Choice - 1;
                MP->current = 0.0;  // Resetar tempo atual
                MP->pause = 0;      // Despausar
                MP->shuffle = 0;    // Desativar modo aleatório
                reorganizeQueue(MP); // Reorganizar fila em modo normal
                break;
            }
        }
        MP->isPlaying = 1;        
    }
}

/**
 * @param PL Ponteiro para a struct Playlist
 */
void DeletePlaylist(Playlist *PL){
    if(PL->Music != NULL) {
        free(PL->Music);
        PL->Music = NULL;
    }
    
    PL->qty           = 0;
    PL->capacity      = 0;
    PL->currentIndex  = -1;
    strcpy(PL->name, "");
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 * @param index Indice da playlist a ser removida
 */
void RemovePlaylistFromPlayer(MusicPlayer *MP, int index){
    if(index < 0 || index >= MP->playlistCount) {
        setColor(RED);
        printf("Indice de playlist invalido.\n");
        setColor(RESET);
        return;
    }

    if(MP->playlistCount <= 0) {
        setColor(RED);
        printf("Nao ha playlists para remover.\n");
        setColor(RESET);
        return;
    }
    
    DeletePlaylist(&MP->playlists[index]);
    
    for(int i = index; i < MP->playlistCount - 1; i++){
        MP->playlists[i] = MP->playlists[i + 1];
    }
    
    MP->playlistCount--;
    
    if(MP->currentPlaylist == index) {
        MP->currentPlaylist = -1;
        MP->isPlaying = 0;
    } else if(MP->currentPlaylist > index) {
        MP->currentPlaylist--;
    }

    setColor(GREEN);
    printf("Playlist removida com sucesso.\n");
    setColor(RESET);
    
    printf("Pressione Enter para continuar...");
    getchar(); // Limpa o buffer
    getchar(); // Espera o usuário pressionar Enter
}

/**
 * @param _Playlist Struct Playlist
 * @param _mode Modo de exibição
 */
void printAllPlaylist(MusicPlayer *MP, int _mode){
    int choice, i;

    if(MP->playlistCount <= 0) {
        setColor(RED);
        printf("Nenhuma playlist encontrada.\n");
        setColor(RESET);
        printf("Pressione Enter para continuar...");
        getchar(); 
        getchar(); 
        return;
    }

    for(i = 0; i < MP->playlistCount; i++){
        setColor(RED); printf("\n%d. ", i+1); setColor(RESET);
        printPlaylistBasic(MP->playlists[i]);
    }
    setColor(YELLOW); printf("\n0. "); setColor(RESET);
    printf("Voltar\n");

    scanf("%d", &choice);

    if(choice == 0){
        return;
    } else if(choice < 1 || choice > MP->playlistCount){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        printf("Pressione Enter para continuar...");
        while(getchar() != '\n'); // Limpa o buffer
        getchar(); // Espera Enter
        printAllPlaylist(MP, _mode);
    } else {        
        if(_mode == 1)
            printPlaylistDetails(MP, MP->playlists[choice-1]);        
        else if(_mode == 2)
            RemovePlaylistFromPlayer(MP, choice-1);
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void CreateForm_PL(MusicPlayer *MP){
    char PlaylistName[100];

    printf("\n=====/");        
    setColor(BLUE); printf(" CRIAR PLAYLIST "); setColor(RESET);
    printf("\\=====\n\n");

    printf("Nome da Playlist: ");
    getchar();

    fgets(PlaylistName, 100, stdin);
    PlaylistName[strcspn(PlaylistName, "\n")] = 0;

    Playlist newPlaylist;
    initPlaylist(&newPlaylist, PlaylistName);
    addPlaylistToPlayer(MP, newPlaylist);
}

/**
 * @param MH Ponteiro para a struct MusicHistory
 */
void clearHistory(MusicHistory *MH){
    MH->top = -1;
}

//MENU

/**
 * @description Mostra o menu principal e retorna a escolha do usuário
 * @param hasActiveMusic Indica se há música ativa no player
 */
int showMenu(int hasActiveMusic){
    int choice;

    printf("\n=====/");        
    setColor(BLUE); printf(" MELODIACODE "); setColor(RESET);
    printf("\\=====\n\n");

    setColor(MAGENTA); printf("1. "); setColor(RESET);
    printf("Mostrar Biblioteca de Musicas\n");

    setColor(MAGENTA); printf("2. "); setColor(RESET);
    printf("Cadastrar Musicas\n");

    setColor(MAGENTA); printf("3. "); setColor(RESET);
    printf("Remover Musicas\n");

    setColor(MAGENTA); printf("4. "); setColor(RESET);
    printf("Buscar Musicas\n");

    setColor(MAGENTA); printf("5. "); setColor(RESET);
    printf("Mostrar playlists\n");

    setColor(MAGENTA); printf("6. "); setColor(RESET);
    printf("Criar playlist\n");

    setColor(MAGENTA); printf("7. "); setColor(RESET);
    printf("Editar playlist\n");

    setColor(MAGENTA); printf("8. "); setColor(RESET);
    printf("Remover playlist\n");

    if(hasActiveMusic){
        setColor(GREEN); printf("9. "); setColor(RESET);
        printf("Voltar ao Player\n");
    }

    setColor(MAGENTA); printf("0. "); setColor(RESET);
    printf("Sair\n");
        
    scanf("%d", &choice);
    getchar();

    int maxChoice = hasActiveMusic ? 9 : 8;
    if( choice < 0 || choice > maxChoice){
        setColor(RED);
        printf("Escolha invalida! Tente novamente.\n");
        setColor(RESET);
        return showMenu(hasActiveMusic);
    }    

    return choice;
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 * @param ML Ponteiro para a struct MusicLib
 * @param _Running Ponteiro para o boleano de execução
 * @param _choice Escolha do menu
 */
void MenuContext(MusicPlayer *MP, MusicLib *ML, bool *_Running, int _choice){
    clearTerminal();
    switch(_choice){
        case 1: //TODO: Mostra Tudo           
            printMusicInLib(ML);
            break;
        case 2: //TODO: Cria Musica a Lib
            CreateForm_MS_LIB(ML);            
            break;
        case 3: //TODO: Remover Musica da Lib
            RemoveMusicFromLib(ML, -1);
            break;
        case 4: //TODO: Buscar Musicas
            SearchMusicInLib(ML);
            break;
        case 5: //TODO: Mostrar Playlists
            printAllPlaylist(MP, 1);
            break;
        case 6: //TODO: Criar Playlist
            CreateForm_PL(MP);
            break;
        case 7: //TODO: Editar Playlist
            printAllPlaylist(MP, 0);

            if(MP->playlistCount <= 0)
                break;
            else             
                playlistMenuContext(MP->playlists,ML, PlaylistMenu() );
            break;
        case 8: //TODO: Remover Playlist
            printAllPlaylist(MP, 2);
            break;
        case 9: //TODO: Voltar ao Player
            if(MP->currentPlaylist >= 0 && MP->currentPlaylist < MP->playlistCount) {
                MP->isPlaying = 1;
                setColor(GREEN); 
                printf("Voltando ao player...\n"); 
                setColor(RESET);
                sleep_ms(1000);
            } else {
                setColor(RED); 
                printf("Nenhuma playlist ativa para voltar!\n"); 
                setColor(RESET);
                printf("Pressione Enter para continuar...");
                getchar();
            }
            break;
        case 0:
            *_Running = false;
            setColor(RED); printf("Saindo do programa...\n"); setColor(RESET);
            break;
        default:
            printf("Escolha invalida! Tente novamente.\n");
            break;
    }
}

/**
 * @param MP Ponteiro para a struct MusicPlayer
 */
void ShowPlayer(MusicPlayer *MP) {
    printf("\033[H\033[J"); 
    
    if (MP->currentPlaylist >= 0 && MP->currentPlaylist < MP->playlistCount) {
        Playlist *currentPL = &MP->playlists[MP->currentPlaylist];

        if (currentPL->currentIndex >= 0 && currentPL->currentIndex < currentPL->qty) {
            Music *m = &currentPL->Music[currentPL->currentIndex];

            printf("\n\t%s - %s\n", m->MusicName, m->ArtistName);
            
            if(MP->pause == 0) {
                setColor(GREEN); printf("\t[TOCANDO]\n"); setColor(RESET);
            } else {
                setColor(YELLOW); printf("\t[PAUSADO]\n"); setColor(RESET);
            }
            
            setColor(CYAN); printf("------------------------------------------------------\n"); setColor(RESET);
            
            double progress = (MP->current / m->MusicDuration) * 100;
            int barWidth = 35;

            char currentTimeStr[10], durationStr[10];
            formatTime(MP->current, currentTimeStr);
            formatTime(m->MusicDuration, durationStr);

            printf("%s [", currentTimeStr);
            int pos = (int)(barWidth * progress / 100);
            for (int i = 0; i < barWidth; i++) {
                if (i < pos) {
                    setColor(BLUE); printf("="); setColor(RESET);
                } else {
                    printf(" ");
                }
            }
            printf("] %s", durationStr);
            
            // Mostrar indicador de modo aleatório
            if(MP->shuffle) {
                setColor(MAGENTA); printf(" [ALEATORIO]"); setColor(RESET);
            }
            printf("\n");                        
        }

        setColor(RED); printf("\n['P'] "); setColor(RESET); printf("pausar/resumir"); 
        setColor(RED); printf("\n['Q'] "); setColor(RESET); printf("parar e voltar ao menu");
        setColor(RED); printf("\n['A'] "); setColor(RESET); printf("Musica Anterior");
        setColor(RED); printf("\n['D'] "); setColor(RESET); printf("Musica Proxima");
        setColor(RED); printf("\n['S'] "); setColor(RESET); printf("Alternar modo aleatorio");
        setColor(RED); printf("\n['C'] "); setColor(RESET); printf("Adicionar musica a fila");
        setColor(RED); printf("\n['E'] "); setColor(RESET); printf("Ver Detalhes da Playlist Atual");
        setColor(RED); printf("\n['Z'] "); setColor(RESET); printf("Ver Fila de Reproducao");
        setColor(RED); printf("\n['X'] "); setColor(RESET); printf("Ver Historico de Reproducao");

        printf("\n\n");
    }

    fflush(stdout); 
}

/**
 * @return Tempo em segundos desde o inicio do programa
 */
double getTimeInSeconds() {
    return (double)clock() / CLOCKS_PER_SEC;
}

int main() {
    bool running = true;
    bool DevMode = true;

    bool GetLast = false;

    double lastTime;

    // Inicializar gerador de números aleatórios
    srand((unsigned int)time(NULL));

    MusicPlayer MP;
    MusicLib ML;
    initMusicPlayer(&MP);
    initMusicLib(&ML);
    
    if(DevMode == true)
    {
        // Criando biblioteca de músicas expandida
        enum Genres popGenre1[] = {POP, -1};
        enum Genres popGenre2[] = {POP, ELECTRONIC, -1};
        enum Genres popGenre3[] = {POP, -1};
        enum Genres popGenre4[] = {POP, FUNK, -1};
        enum Genres popGenre5[] = {POP, -1};
        enum Genres rockGenre1[] = {ROCK, -1};
        enum Genres rockGenre2[] = {ROCK, CLASSIC, -1};
        enum Genres rockGenre3[] = {ROCK, -1};
        enum Genres rockGenre4[] = {ROCK, HIPHOP, -1};
        enum Genres rockGenre5[] = {ROCK, POP, -1};
        enum Genres hiphopGenre1[] = {HIPHOP, -1};
        enum Genres hiphopGenre2[] = {HIPHOP, -1};
        enum Genres hiphopGenre3[] = {HIPHOP, POP, -1};
        enum Genres hiphopGenre4[] = {HIPHOP, ELECTRONIC, -1};
        enum Genres hiphopGenre5[] = {HIPHOP, -1};
        enum Genres jazzGenre[] = {JAZZ, -1};
        enum Genres jazzGenre2[] = {JAZZ, CLASSIC, -1};
        enum Genres jazzGenre3[] = {JAZZ, ELECTRONIC, -1};
        enum Genres electronicGenre[] = {ELECTRONIC, -1};
        enum Genres electronicGenre2[] = {ELECTRONIC, POP, -1};
        enum Genres electronicGenre3[] = {ELECTRONIC, HIPHOP, -1};
        enum Genres funkGenre[] = {FUNK, ELECTRONIC, -1};
        enum Genres funkGenre2[] = {FUNK, POP, -1};
        enum Genres classicalGenre[] = {CLASSICAL, -1};
        enum Genres classicalGenre2[] = {CLASSICAL, JAZZ, -1};
        
        Music libMusic[30];
        
        // Músicas Pop (8 músicas)
        initMusic(&libMusic[0], "Blinding Lights", "The Weeknd", popGenre1, 193);
        initMusic(&libMusic[1], "Levitating", "Dua Lipa", popGenre2, 230);
        initMusic(&libMusic[2], "Anti-Hero", "Taylor Swift", popGenre3, 202);
        initMusic(&libMusic[3], "As It Was", "Harry Styles", popGenre4, 167);
        initMusic(&libMusic[4], "Watermelon Sugar", "Harry Styles", popGenre1, 174);
        initMusic(&libMusic[5], "Bad Habits", "Ed Sheeran", popGenre5, 231);
        initMusic(&libMusic[6], "Stay", "The Kid LAROI & Justin Bieber", popGenre1, 141);
        initMusic(&libMusic[7], "Good 4 U", "Olivia Rodrigo", popGenre3, 178);
        
        // Músicas Rock (7 músicas)
        initMusic(&libMusic[8], "Bohemian Rhapsody", "Queen", rockGenre1, 355);
        initMusic(&libMusic[9], "Stairway to Heaven", "Led Zeppelin", rockGenre2, 481);
        initMusic(&libMusic[10], "Sweet Child O' Mine", "Guns N' Roses", rockGenre3, 335);
        initMusic(&libMusic[11], "Hotel California", "Eagles", rockGenre2, 391);
        initMusic(&libMusic[12], "Smells Like Teen Spirit", "Nirvana", rockGenre4, 302);
        initMusic(&libMusic[13], "Don't Stop Believin'", "Journey", rockGenre5, 251);
        initMusic(&libMusic[14], "Thunderstruck", "AC/DC", rockGenre1, 292);
        
        // Músicas Hip Hop (6 músicas)
        initMusic(&libMusic[15], "HUMBLE.", "Kendrick Lamar", hiphopGenre1, 178);
        initMusic(&libMusic[16], "God's Plan", "Drake", hiphopGenre2, 191);
        initMusic(&libMusic[17], "Sicko Mode", "Travis Scott", hiphopGenre3, 308);
        initMusic(&libMusic[18], "Old Town Road", "Lil Nas X", hiphopGenre4, 157);
        initMusic(&libMusic[19], "Sunflower", "Post Malone & Swae Lee", hiphopGenre5, 158);
        initMusic(&libMusic[20], "Rockstar", "Post Malone ft. 21 Savage", hiphopGenre1, 218);
        
        // Músicas Jazz & Electronic & Variadas (9 músicas)
        initMusic(&libMusic[21], "Take Five", "Dave Brubeck", jazzGenre, 325);
        initMusic(&libMusic[22], "Blue in Green", "Miles Davis", jazzGenre2, 337);
        initMusic(&libMusic[23], "So What", "Miles Davis", jazzGenre3, 563);
        initMusic(&libMusic[24], "Strobe", "Deadmau5", electronicGenre, 645);
        initMusic(&libMusic[25], "Clarity", "Zedd ft. Foxes", electronicGenre2, 271);
        initMusic(&libMusic[26], "Titanium", "David Guetta ft. Sia", electronicGenre3, 245);
        initMusic(&libMusic[27], "Get Lucky", "Daft Punk", funkGenre, 370);
        initMusic(&libMusic[28], "Uptown Funk", "Mark Ronson ft. Bruno Mars", funkGenre2, 269);
        initMusic(&libMusic[29], "Claire de Lune", "Claude Debussy", classicalGenre, 300);
        
        // Adicionando todas as músicas à biblioteca
        for(int i = 0; i < 30; i++) {
            addMusicToLib(&ML, libMusic[i]);
        }
        
        // Criando playlists maiores e mais diversas
        Playlist playlist1, playlist2, playlist3, playlist4, playlist5, playlist6;
        
        // Playlist 1 - Pop Mega Hits (8 músicas)
        initPlaylist(&playlist1, "Pop Mega Hits");
        for(int i = 0; i < 8; i++) {
            addMusicToPlaylist(&playlist1, libMusic[i]);
        }
        
        // Playlist 2 - Rock Legends (7 músicas)
        initPlaylist(&playlist2, "Rock Legends");
        for(int i = 8; i < 15; i++) {
            addMusicToPlaylist(&playlist2, libMusic[i]);
        }
        
        // Playlist 3 - Hip Hop Fire (6 músicas)
        initPlaylist(&playlist3, "Hip Hop Fire");
        for(int i = 15; i < 21; i++) {
            addMusicToPlaylist(&playlist3, libMusic[i]);
        }
        
        // Playlist 4 - Electronic Vibes (6 músicas)
        initPlaylist(&playlist4, "Electronic Vibes");
        addMusicToPlaylist(&playlist4, libMusic[24]); // Strobe
        addMusicToPlaylist(&playlist4, libMusic[25]); // Clarity
        addMusicToPlaylist(&playlist4, libMusic[26]); // Titanium
        addMusicToPlaylist(&playlist4, libMusic[1]);  // Levitating (Pop/Electronic)
        addMusicToPlaylist(&playlist4, libMusic[27]); // Get Lucky
        addMusicToPlaylist(&playlist4, libMusic[28]); // Uptown Funk
        
        // Playlist 5 - Chill & Jazz (5 músicas)
        initPlaylist(&playlist5, "Chill & Jazz");
        addMusicToPlaylist(&playlist5, libMusic[21]); // Take Five
        addMusicToPlaylist(&playlist5, libMusic[22]); // Blue in Green
        addMusicToPlaylist(&playlist5, libMusic[23]); // So What
        addMusicToPlaylist(&playlist5, libMusic[29]); // Claire de Lune
        addMusicToPlaylist(&playlist5, libMusic[4]);  // Watermelon Sugar (chill pop)
        
        // Playlist 6 - Mix Total (10 músicas variadas)
        initPlaylist(&playlist6, "Mix Total");
        addMusicToPlaylist(&playlist6, libMusic[0]);  // Blinding Lights
        addMusicToPlaylist(&playlist6, libMusic[8]);  // Bohemian Rhapsody
        addMusicToPlaylist(&playlist6, libMusic[15]); // HUMBLE.
        addMusicToPlaylist(&playlist6, libMusic[24]); // Strobe
        addMusicToPlaylist(&playlist6, libMusic[21]); // Take Five
        addMusicToPlaylist(&playlist6, libMusic[13]); // Don't Stop Believin'
        addMusicToPlaylist(&playlist6, libMusic[19]); // Sunflower
        addMusicToPlaylist(&playlist6, libMusic[27]); // Get Lucky
        addMusicToPlaylist(&playlist6, libMusic[7]);  // Good 4 U
        addMusicToPlaylist(&playlist6, libMusic[11]); // Hotel California
        
        // Adicionando as playlists ao player
        addPlaylistToPlayer(&MP, playlist1);
        addPlaylistToPlayer(&MP, playlist2);
        addPlaylistToPlayer(&MP, playlist3);
        addPlaylistToPlayer(&MP, playlist4);
        addPlaylistToPlayer(&MP, playlist5);
        addPlaylistToPlayer(&MP, playlist6);
        
        printf("\n=== BIBLIOTECA E PLAYLISTS DE TESTE EXPANDIDAS ===\n");
        printf("Biblioteca com %d musicas criada!\n", ML.top + 1);
        printf("6 playlists foram criadas com musicas variadas!\n");
        printf("- Pop Mega Hits (8 musicas)\n");
        printf("- Rock Legends (7 musicas)\n");
        printf("- Hip Hop Fire (6 musicas)\n");
        printf("- Electronic Vibes (6 musicas)\n");
        printf("- Chill & Jazz (5 musicas)\n");
        printf("- Mix Total (10 musicas)\n\n");
    }   

    while (running) {                        
        if(MP.isPlaying == 0) {
            GetLast = false;            
            int hasActiveMusic = (MP.currentPlaylist >= 0 && MP.currentPlaylist < MP.playlistCount);
            MenuContext(&MP, &ML, &running, showMenu(hasActiveMusic));
        } else {       
            if(GetLast == false) {
                lastTime = getTimeInSeconds();
                GetLast  = true;
            }
            
            double currentTime = getTimeInSeconds();
            double deltaTime  = currentTime - lastTime;
            lastTime = currentTime;

            if(MP.pause == 0) {                
                MP.current += deltaTime;
                
                if(MP.current >= 
                   MP.playlists[MP.currentPlaylist].Music[MP.playlists[MP.currentPlaylist].currentIndex].MusicDuration) {                    
                    nextMusic(&MP);
                }
            }         

            ShowPlayer(&MP);            
            usleep(100000);

            if (kbhit_nonblock()) {
                char ch = getch_nonblock();
                if (ch == 'p' || ch == 'P') {
                    MP.pause = !MP.pause;
                } else if (ch == 'q' || ch == 'Q') {
                    MP.isPlaying = 0;
                    clearTerminal();
                } else if (ch == 'a' || ch == 'A') {                    
                    previousMusic(&MP);
                    MP.pause = 0; 
                } else if (ch == 'd' || ch == 'D') {                    
                    nextMusic(&MP);
                    MP.pause = 0;
                } else if (ch == 's' || ch == 'S') {                    
                    toggleShuffle(&MP);
                } else if (ch == 'c' || ch == 'C') {                    
                    addMusicToQueueFromLibrary(&MP, &ML);
                } else if (ch == 'e' || ch == 'E') {                    
                    showCurrentPlaylistDetails(&MP);
                } else if (ch == 'z' || ch == 'Z') {                    
                    showQueue(&MP);
                } else if (ch == 'x' || ch == 'X') {                    
                    showHistory(&MP);
                }
            }
        }
    }
    
    return 0;
}