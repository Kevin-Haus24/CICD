#!/bin/bash
if [ "$1" != "0" ]; then
  bash $CI_PROJECT_DIR/src/tg.sh "❌ Failed"
  exit $1
else 
  bash $CI_PROJECT_DIR/src/tg.sh "✅ Success"
fi