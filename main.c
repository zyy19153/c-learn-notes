#include <raylib.h>

typedef struct Sprite {
  Texture2D texture;
  Rectangle dest_rect;
  Vecter2 vel;
} Sprite;

void move_player(Sprite *player) {
  if (IsKeyDown(KEY_A)) player->dest_rect.x -= 100 * GetFrameTime();
  if (IsKeyDown(KEY_D)) player->dest_rect.x += 100 * GetFrameTime();
  if (IsKeyDown(KEY_W)) player->dest_rect.y -= 100 * GetFrameTime();
  if (IsKeyDown(KEY_S)) player->dest_rect.y += 100 * GetFrameTime();
}

int main() {
  InitWindow(600, 400, "Raylib Window");

  Image ori_player_image = LoadImage("d:/code-repository/BlueBoyAdventure/res/player/boy_down_1.png");
  //ImageResize(&ori_player_image, 160, 160);
  Texture2D player_image = LoadTextureFromImage(ori_player_image);

  Sprite player = (Sprite) {
    .texture = player_image,
    .dest_rect = (Rectangle) {
      .x = 10.0,
      .y = 100.0,
      .width = 100.0,
      .height = 100.0,
    }
  };

  while (!WindowShouldClose()) {

    // update section
    move_player(&player);
    

    // draw section
    BeginDrawing();
    ClearBackground(SKYBLUE);

    // DrawTexture(player_image, 10, 100, RAYWHITE);

    Rectangle srcRec = {0, 0, 16, 16};
    Vector2 origin = {0, 0};
    DrawTexturePro(player.texture, srcRec, player.dest_rect, origin, 0.0, RAYWHITE);

    EndDrawing();
  }

  UnloadTexture(player_image);

  CloseWindow();

  return 0;
}
