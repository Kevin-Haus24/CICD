#!/bin/bash

set -e

if [ -f $CI_PROJECT_DIR/src/.env ]; then
  export $(grep -v '^#' $CI_PROJECT_DIR/src/.env | xargs)
else
  echo "❌ .env file not found!"
  exit 1
fi

URL="https://api.telegram.org/bot$TELEGRAM_BOT_TOKEN/sendMessage"
TEXT="Job $CI_JOB_NAME status: $1%0A%0AProject:+$CI_PROJECT_NAME%0AURL:+$CI_PROJECT_URL/pipelines/$CI_PIPELINE_ID/%0ABranch:+$CI_COMMIT_REF_SLUG"

curl -s -X POST $URL -d "chat_id=$TELEGRAM_USER_ID&text=$TEXT" > /dev/null