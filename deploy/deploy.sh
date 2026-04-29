#!/bin/bash

set -e

if [ -f src/deploy/.env ]; then
  export $(grep -v '^#' src/deploy/.env | xargs)
else
  echo "❌ .env file not found!"
  exit 1
fi

echo "🚀 Deploying to $REMOTE_USER@$REMOTE_HOST..."
ssh -i "$SSH_KEY_PATH" "$REMOTE_USER@$REMOTE_HOST" "echo '✅ Connected to $REMOTE_HOST'"

scp -i "$SSH_KEY_PATH" src/SimpleBashUtils/src/cat/s21_cat "$REMOTE_USER@$REMOTE_HOST:/tmp/s21_cat"
scp -i "$SSH_KEY_PATH" src/SimpleBashUtils/src/grep/s21_grep "$REMOTE_USER@$REMOTE_HOST:/tmp/s21_grep"

ssh $REMOTE_USER@$REMOTE_HOST 'sudo mv /tmp/s21_cat '$REMOTE_PATH' && sudo chmod +x '$REMOTE_PATH'/s21_cat'
ssh $REMOTE_USER@$REMOTE_HOST 'sudo mv /tmp/s21_grep '$REMOTE_PATH' && sudo chmod +x '$REMOTE_PATH'/s21_grep'

ssh -i "$SSH_KEY_PATH" "$REMOTE_USER@$REMOTE_HOST" "ls -l $REMOTE_PATH/s21_* && echo '✅  Deploy complete!'"