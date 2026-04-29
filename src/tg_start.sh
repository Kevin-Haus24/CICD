#!/bin/bash

set -e

if [ -f $CI_PROJECT_DIR/src/.env ]; then
  export $(grep -v '^#' $CI_PROJECT_DIR/src/.env | xargs)
else
  echo "❌ .env file not found!"
  exit 1
fi

URL="https://api.telegram.org/bot$TELEGRAM_BOT_TOKEN/sendMessage"
curl -s -X POST $URL -d "chat_id=$TELEGRAM_USER_ID&text=START" > /dev/null