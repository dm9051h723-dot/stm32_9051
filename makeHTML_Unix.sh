cd html
# -c 1: 啟用 Heatshrink 壓縮以節省 Flash 空間
find . | ../mkespfsimage -c 1 > ../webpages.neonrtfs
cd ..
