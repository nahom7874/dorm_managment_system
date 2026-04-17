#include "UuidService.h"

QString UuidService::generateUuid() {
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}
