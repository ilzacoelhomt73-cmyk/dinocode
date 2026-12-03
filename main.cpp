#include <fstream>
#include <iostream>
#include <raylib.h>
#include <string>
#include <vector>

float speed = 550.0f;
float gravity = 1100.0f;
float jumpForce = -520.0f;
float velocityY = 100.0f;
bool onGround = true;
int pontos = 0;
float x = 1280;

bool silvio_in_game = true;

Camera2D camera = {0};

int main(int argc, char *argv[]) {
  if (argc < 2) {
    std::cerr << "Uso: ./dino arquivo.txt\n";
    return 1;
  }

  InitWindow(1280, 720, "dinobosta");
  InitAudioDevice();
  SetTraceLogLevel(LOG_WARNING);
  SetTargetFPS(60);

  std::ifstream arquivo(argv[1]);
  std::vector<std::string> linhas;
  std::string linha;

  Sound som_silvio = LoadSound("assets/nao-consegue.mp3");
  Sound aiai = LoadSound("assets/aiai.mp3");
  Sound pulo = LoadSound("assets/pulo.mp3");
  Sound musica_fundo = LoadSound("assets/zonin.mp3");
  Texture2D silvio = LoadTexture("assets/silvio.png");

  SetSoundVolume(musica_fundo, 3.0f);
  SetSoundVolume(pulo, 0.7f);
  SetSoundVolume(som_silvio, 0.8f);
  SetSoundVolume(aiai, 0.8f);
  PlaySound(musica_fundo);

  if (!arquivo.is_open()) {
    UnloadSound(som_silvio);
    UnloadSound(aiai);
    UnloadSound(pulo);
    UnloadSound(musica_fundo);
    UnloadTexture(silvio);
    CloseAudioDevice();
    CloseWindow();
    return 1;
  }

  while (std::getline(arquivo, linha)) {
    if (linha.find_first_not_of(" \t\r") == std::string::npos)
      continue;

    linhas.push_back(linha);
  }

  arquivo.close();

  if (linhas.empty()) {
    UnloadSound(som_silvio);
    UnloadSound(aiai);
    UnloadSound(pulo);
    UnloadSound(musica_fundo);
    UnloadTexture(silvio);
    CloseAudioDevice();
    CloseWindow();
    return 67;
  }

  Texture2D dino = LoadTexture("assets/IMG_20261129_161200.png");

  Vector2 pos = {100, 200};

  int fontSize = 40;
  int indice = 0;
  std::string obstaculoTexto = linhas[indice];

  bool colisaoanterior = false;
  bool morreu = false;
  bool colidiu = false;
  bool silvio_ativo = false;
  bool som_tocado = false;
  bool silvio_caindo = false;

  float silvioY = -200;
  float silvioRotacao = 0;
  float silvioVelocidadeY = 900;
  float silvioVelocidadeRotacao = 720;
  float silvioVelocidadeX = 600;

  int proximo_silvio = 500;

  camera.offset = {640, 360};
  camera.target = {100, 200};
  camera.rotation = 0;
  camera.zoom = 1.0f;

  Rectangle obstacle = {800.0f, (float)(200 + dino.height - fontSize),
                        (float)MeasureText(obstaculoTexto.c_str(), fontSize),
                        (float)fontSize};

  float obstacleSpeed = 250.0f;
  int tentativas = 0;

  Rectangle botao = {440, 380, 400, 80};

  while (!WindowShouldClose()) {
    if (!IsSoundPlaying(musica_fundo)) {
      PlaySound(musica_fundo);
    }

    float dt = GetFrameTime();

    if (!morreu) {
      pos.x += speed * dt;

      speed += 10.0f * dt;
      if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_SPACE) ||
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) &&
          onGround) {

        PlaySound(pulo);

        float multiplicador = 1.0f + (obstacle.width / 500.0f);

        if (multiplicador > 3.0f)
          multiplicador = 3.0f;

        velocityY = jumpForce * multiplicador;
        onGround = false;
      }

      velocityY += gravity * dt;
      pos.y += velocityY * dt;

      if (pos.y >= 200) {
        pos.y = 200;
        velocityY = 0;
        onGround = true;
      }

      camera.target = {pos.x + dino.width / 2.0f, pos.y + dino.height / 2.0f};

      obstacle.x -= obstacleSpeed * dt;

      if (obstacle.x + obstacle.width < camera.target.x - 640) {
        indice++;

        if (indice >= linhas.size())
          indice = 0;

        obstaculoTexto = linhas[indice];

        obstacle.width = MeasureText(obstaculoTexto.c_str(), fontSize);
        obstacle.height = fontSize;
        obstacle.x = camera.target.x + 640 + GetRandomValue(150, 450);
        obstacle.y = 200 + dino.height - fontSize;
      }

      Rectangle dinoHitbox = {pos.x, pos.y, (float)dino.width,
                              (float)dino.height};

      bool collision = CheckCollisionRecs(dinoHitbox, obstacle);

      if (collision && !colisaoanterior) {
        tentativas++;
        morreu = true;
      }

      colisaoanterior = collision;
    }

    BeginDrawing();

    if (morreu) {
      ClearBackground(BLACK);

      const char *mensagem = "VOCE MORREU";
      int largura = MeasureText(mensagem, 60);

      DrawText(mensagem, (1280 - largura) / 2, 230, 60, RED);

      DrawRectangleRec(botao, DARKGRAY);
      DrawRectangleLinesEx(botao, 3, RED);

      const char *textoBotao = "TENTAR NOVAMENTE";
      int larguraBotao = MeasureText(textoBotao, 30);

      DrawText(textoBotao, (int)(botao.x + (botao.width - larguraBotao) / 2),
               (int)(botao.y + (botao.height - 30) / 2), 30, WHITE);

      Vector2 mouse = GetMousePosition();

      if (CheckCollisionPointRec(mouse, botao)) {
        DrawRectangleLinesEx(botao, 4, WHITE);

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
          morreu = false;
          speed = 550.0f;
          pos = {100, 200};
          velocityY = 0;
          onGround = true;
          indice = 0;
          pontos = 0;
          x = 1280;
          colidiu = false;
          silvio_ativo = false;
          som_tocado = false;
          silvio_caindo = false;
          silvioY = -200;
          silvioRotacao = 0;
          proximo_silvio = 500;

          obstaculoTexto = linhas[indice];
          obstacle.width = MeasureText(obstaculoTexto.c_str(), fontSize);
          obstacle.height = fontSize;
          obstacle.x = 800;
          obstacle.y = 200 + dino.height - fontSize;

          colisaoanterior = false;

          camera.target = {100 + dino.width / 2.0f, 200 + dino.height / 2.0f};
        }
      }

    } else {
      ClearBackground(WHITE);

      pontos++;
      if (silvio_in_game) {
        if (pontos >= proximo_silvio && !silvio_ativo && !colidiu) {
          silvio_ativo = true;
          silvio_caindo = true;

          x = camera.target.x + GetRandomValue(300, 700);
          silvioY = -silvio.height;
          silvioRotacao = 0;

          if (!som_tocado) {
            PlaySound(som_silvio);
            som_tocado = true;
          }
        }
      }
      if (silvio_ativo) {
        silvioRotacao += silvioVelocidadeRotacao * dt;
        x -= silvioVelocidadeX * dt;

        if (silvio_caindo) {
          silvioY += silvioVelocidadeY * dt;

          if (silvioY >= 200) {
            silvioY = 200;
            silvio_caindo = false;
          }
        }
      }

      BeginMode2D(camera);

      DrawRectangle(obstacle.x - 5, obstacle.y - 5, obstacle.width + 10,
                    fontSize + 10, WHITE);

      DrawText(obstaculoTexto.c_str(), obstacle.x, obstacle.y, fontSize, BLACK);

      DrawTextureV(dino, pos, WHITE);

      if (silvio_ativo) {
        Rectangle silvio_retangulo = {x, silvioY, (float)silvio.width,
                                      (float)silvio.height};

        Rectangle dino_retangulo = {pos.x, pos.y, (float)dino.width,
                                    (float)dino.height};

        DrawTexturePro(
            silvio, {0, 0, (float)silvio.width, (float)silvio.height},
            {x + silvio.width / 2.0f, silvioY + silvio.height / 2.0f,
             (float)silvio.width, (float)silvio.height},
            {silvio.width / 2.0f, silvio.height / 2.0f}, silvioRotacao, WHITE);

        if (!colidiu && CheckCollisionRecs(dino_retangulo, silvio_retangulo)) {
          colidiu = true;
          PlaySound(aiai);
          morreu = true;
        }

        if (x + silvio.width < camera.target.x - 640) {
          silvio_ativo = false;
          silvio_caindo = false;
          som_tocado = false;
          proximo_silvio = pontos + GetRandomValue(300, 1000);
        }
      }

      EndMode2D();

      DrawText(TextFormat("pontos: %d", pontos), 20, 20, 30, GREEN);
    }

    EndDrawing();
  }

  UnloadTexture(dino);
  UnloadTexture(silvio);
  UnloadSound(som_silvio);
  UnloadSound(aiai);
  UnloadSound(pulo);
  UnloadSound(musica_fundo);
  CloseAudioDevice();
  CloseWindow();

  return 0;
}
