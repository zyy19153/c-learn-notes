#include <stdio.h>
#include <raylib.h>
#include <vector>

#define DEBUG_MODE 0

enum SpriteDirection {
  Left = -1,
  Right = 1
};

typedef struct Sprite {
  Texture2D texture;
  Rectangle dest_rect;
  Vector2 vel;
  SpriteDirection dir;
} Sprite;

const int level[] = {
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 1, 0,
  0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 1, 1, 0, 1, 0, 0,
  1, 1, 1, 1, 1, 1, 1, 1,
};

std::vector<Sprite> load_level(Texture2D temp_texture) {

  std::vector<Sprite> sprites;

  const int level_width = 8;
  const int level_height = 5;

  for (size_t i = 0; i < level_width*level_height; ++i) {
    size_t x = i % level_width;
    size_t y = i / level_width;

    if (level[i] > 0) {
      sprites.push_back((Sprite) {
          .texture = temp_texture,
          .dest_rect = (Rectangle) {
            .x = x * 64.0f,
            .y = y * 64.0f,
            .width = 64.0f,
            .height = 64.0f,
          },
          .dir = SpriteDirection::Right,
        });
    }
  }

  return sprites;
}

void move_player(Sprite *player) {
  player->vel.x = 0;
  if (IsKeyDown(KEY_D)) {
    player->vel.x += 64.0;
    player->dir = SpriteDirection::Right;
  }
  if (IsKeyDown(KEY_A)) {
    player->vel.x -= 64.0;
    player->dir = SpriteDirection::Left;
  }
  if (IsKeyPressed(KEY_SPACE)) {
    player->vel.y -= 600.0;
#if DEBUG_MODE     
    printf("Pressed Space\n");
    printf("player->vel.x = %f\n", player->vel.x);
    printf("player->vel.y = %f\n", player->vel.y);
    printf("player->dest_rect.x = %f\n", player->dest_rect.x);
    printf("player->dest_rect.y = %f\n", player->dest_rect.y);
    printf("GetFrameTime = %f\n", GetFrameTime());
#endif    
  }
  //if (IsKeyDown(KEY_S)) player->vel.y += 100.0;
}

void apply_gravity(Sprite *player) {
  player->vel.y += 200 * GetFrameTime();
  //player->vel.y += 100 * GetFrameTime();
  if (player->vel.y >= 600) player->vel.y = 600;
}

void apply_vel_x(Sprite *player) {
  player->dest_rect.x += player->vel.x * GetFrameTime();
}

void apply_vel_y(Sprite *player) {
  player->dest_rect.y += player->vel.y * GetFrameTime();
}

Rectangle player_rectangle(Sprite *player) {
  return (Rectangle) {
    .x = player->dest_rect.x + 8.0f,
    .y = player->dest_rect.y + 8.0f,
    .width = player->dest_rect.width - 8.0f,
    .height = player->dest_rect.height - 8.0f,
  };
}

void check_collision_x(Sprite *player, std::vector<Sprite> &tiles) {

  Rectangle hitbox = player_rectangle(player);

  for (const auto& tile: tiles) {
    // if player's rect intersects tile's rect
    if (CheckCollisionRecs(hitbox, tile.dest_rect)) {
      // reverse the overlap
      if (hitbox.x > tile.dest_rect.x) {
        player->dest_rect.x = tile.dest_rect.x + tile.dest_rect.width;
      } else {
        player->dest_rect.x = tile.dest_rect.x - hitbox.width;
      }
    }
  }
}

void check_collision_y(Sprite *player, std::vector<Sprite> &tiles) {

  Rectangle hitbox = player_rectangle(player);

  for (const auto& tile: tiles) {
    // if player's rect intersects tile's rect
    if (CheckCollisionRecs(hitbox, tile.dest_rect)) {
      // reverse the overlap
      if (hitbox.y > tile.dest_rect.y) {
        player->dest_rect.y = tile.dest_rect.y + tile.dest_rect.height;
      } else {
        player->dest_rect.y = tile.dest_rect.y - hitbox.height;
      }
    }
  }
}

int main() {
  InitWindow(1080*1.5, 960*1.5, "Blue Boy Adventure");

  Image ori_player_image = LoadImage("d:/code-repository/BlueBoyAdventure/res/player/boy_down_1.png");
  //ImageResize(&ori_player_image, 160, 160);
  Texture2D player_image = LoadTextureFromImage(ori_player_image);

  Sprite player = (Sprite) {
    .texture = player_image,
    .dest_rect = (Rectangle) {
      .x = 10.0,
      .y = 100.0,
      .width = 64.0,
      .height = 64.0,
    },
    .dir = SpriteDirection::Right
  };

  std::vector<Sprite> level_tiles = load_level(player_image);

  while (!WindowShouldClose()) {

    // update section
    move_player(&player);
    apply_gravity(&player);
    apply_vel_y(&player);
    check_collision_y(&player, level_tiles);
    apply_vel_x(&player);
    check_collision_x(&player, level_tiles);

    if (player.dest_rect.y > GetScreenHeight() - player.dest_rect.height) {
      player.dest_rect.y = GetScreenHeight() - player.dest_rect.height;
    }
    
    // draw section
    BeginDrawing();
    ClearBackground(SKYBLUE);

    Rectangle srcRec = {0, 0, 16, 16};
    Vector2 origin = {0, 0};

    for (size_t i = 0; i < level_tiles.size(); i++) {
      DrawTexturePro(level_tiles[i].texture, srcRec, level_tiles[i].dest_rect, origin, 0.0, RAYWHITE);
    }

    // DrawTexture(player_image, 10, 100, RAYWHITE);

    Rectangle player_srcRec = {0, 0, 16*static_cast<float>(player.dir), 16};
    DrawTexturePro(player.texture, player_srcRec, player.dest_rect, origin, 0.0, RAYWHITE);

    EndDrawing();
  }

  UnloadTexture(player_image);

  CloseWindow();

  return 0;
}
