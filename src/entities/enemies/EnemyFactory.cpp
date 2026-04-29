#include "EnemyFactory.h"

#include "Botom.h"
#include "FlyingFoogaFoog.h"
#include "Tornado.h"
#include "Iceberg.h"
#include "bosses/Mogera.h"
#include "bosses/Gamakichi.h"
#include "../../util/StringHelp.h"

Enemy* EnemyFactory::create(const std::string& type, ColorVariant variant, Vec2 spawnPos) {
    std::string t = strhelp::toLower(type);
    Enemy* e = nullptr;
    if      (t == "botom")            e = new Botom(variant);
    else if (t == "flyingfoogafoog" ||
             t == "flying" ||
             t == "fooga")            e = new FlyingFoogaFoog(variant);
    else if (t == "tornado")          e = new Tornado(variant);
    else if (t == "iceberg")          e = new Iceberg(variant);
    else if (t == "mogera")           e = new Mogera();
    else if (t == "gamakichi")        e = new Gamakichi();
    if (e) e->setPosition(spawnPos);
    return e;
}
