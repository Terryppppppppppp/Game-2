#include "Player.h"

// fixed settings
namespace PlayerSetting {
    constexpr int init_HP = 3;
    constexpr int init_coin = 10000;
    constexpr int coin_freq = 60;
    constexpr int coin_increase = 50;
};

Player::Player()
    : HP(PlayerSetting::init_HP),
      coin(PlayerSetting::init_coin),
      score(0)                       // 初始化分數
{
    coin_freq = PlayerSetting::coin_freq;
    coin_increase = PlayerSetting::coin_increase;
    coin_counter = coin_freq;
}

void Player::update() {
    if (coin_counter > 0) {
        --coin_counter;
    } else {
        coin += coin_increase;
        coin_counter = coin_freq;
    }
}

void Player::reset() {
    HP = PlayerSetting::init_HP;
    coin = PlayerSetting::init_coin;
    score = 0;              // 每次重新開始 / 回到選關都清零
    coin_counter = coin_freq;
}
