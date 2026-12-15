# 康威生命遊戲｜Conway's Game of Life

這是人工智慧導論課程的人工生命專題，使用 **C++17** 與 [raylib](https://www.raylib.com/) 實作康威生命遊戲。單族群有 12 種開局，雙族群有 5 種開局，兩種模式都包含空白棋盤。玩家可以手動編輯細胞、暫停、單步演化，或重置到第 0 代。

## 下載與執行

**[下載最新版 Windows 64 位元遊戲包](https://github.com/charlesjian95-source/life_game-for-Introduction-of-AI/releases/latest/download/Conway-Windows-x64.zip)** · [查看 Release](https://github.com/charlesjian95-source/life_game-for-Introduction-of-AI/releases/latest)

1. 下載 `Conway-Windows-x64.zip`。
2. 對 ZIP 按右鍵，選擇「全部解壓縮」。
3. 開啟解壓縮後的 `Conway` 資料夾。
4. 執行 `life_game.exe`。

遊玩不需要安裝 VS Code、MSYS2 或編譯器。請保留整個資料夾的內容：

```text
Conway/
├── life_game.exe
├── libraylib.dll
├── glfw3.dll
├── libgcc_s_seh-1.dll
├── libstdc++-6.dll
├── libwinpthread-1.dll
├── README.txt
└── licenses/
```

**請下載 Release 的完整遊戲包，不要只下載儲存庫裡的 `.exe`，也不要直接在 ZIP 裡執行。** EXE 和 DLL 必須放在同一個資料夾。分享給朋友時，請傳整個 ZIP 或上方的下載連結。

下載包的功能以該 Release 的說明為準。以下操作適用於目前的原始碼，自行建置請參考[開發與編譯](#開發與編譯)。

## 操作方式

使用前請將輸入法切換到 **英數模式（英／ENG）**，避免 SPACE 被中文輸入法攔截。

### 選單

| 按鍵 | 功能 |
| --- | --- |
| ↑／↓ | 移動箭頭、選擇模式 |
| → | 從單族群選單進入雙族群選單 |
| ← | 從雙族群選單返回單族群選單 |
| SPACE | 進入選取的模式，選取 Quit 時結束程式 |
| ESC／視窗右上角 × | 結束程式 |

### 遊戲畫面

每局進入時會暫停在第 0 代，畫面顯示目前的代數。雙族群以紅色和藍色區分。

| 按鍵 | 功能 |
| --- | --- |
| ↑／↓／←／→ | 移動游標，一次一格 |
| 左 Ctrl | 暫停或繼續演化 |
| N | 暫停時前進一代 |
| R | 重新載入目前的預設地圖，回到第 0 代並暫停 |
| 1／2 | 在雙族群模式選擇要放置的族群，1 為紅色，2 為藍色 |
| SPACE | 暫停時在游標所在的空格放置細胞 |
| 左 Alt | 清除游標所在格的細胞 |
| Q | 返回單族群選單 |
| ESC／視窗右上角 × | 結束程式 |

## 內建模式

### 單族群

| 編號 | 模式 | 類型與特徵 |
| --- | --- | --- |
| 1 | Block | 靜態圖案 |
| 2 | Beehive | 靜態圖案 |
| 3 | Blinker | 週期 2 的振盪器 |
| 4 | Toad | 週期 2 的振盪器 |
| 5 | Beacon | 週期 2 的振盪器 |
| 6 | Pulsar | 週期 3 的振盪器；選單顯示為 Pulse |
| 7 | Glider | 滑翔機 |
| 8 | LWSS | 輕型太空船 |
| 9 | R-pentomino | 長時間演化的初始圖案 |
| 10 | Acorn | 長時間演化的初始圖案 |
| 11 | Gosper Glider Gun | 持續產生滑翔機的圖案 |
| 12 | Void | 空白棋盤 |

### 雙族群

| 編號 | 模式 | 初始圖案 |
| --- | --- | --- |
| 1 | Dual Block | 兩族各有一個方塊 |
| 2 | Mixed Blinker | 由 2 個紅色、1 個藍色細胞組成的振盪器 |
| 3 | Dual Glider | 兩族各有一個滑翔機 |
| 4 | Random | 固定的 20 × 20 圖案，紅藍各 60 個細胞 |
| 5 | Void | 空白棋盤 |

可用 Mixed Blinker 觀察出生規則。開局紅 2、藍 1，按一次 N 後會變成紅 3、藍 0。按 R 可以回到初始圖案。

## 生命遊戲規則

每格根據周圍八格的活細胞數計算下一代。整張棋盤以同一代的狀態為基準，同步更新。

- 活細胞有 2 或 3 個活鄰居時繼續存活。
- 活細胞少於 2 個或多於 3 個活鄰居時死亡。
- 死細胞恰好有 3 個活鄰居時誕生。

這套規則也記為 **B3/S23**。雙族群模式會把紅藍鄰居加總來判斷出生與存活。存活的細胞保留原族群，出生的細胞歸給三個活鄰居中占多數的族群。每格最多容納一個細胞。

## 開發與編譯

Windows 建置使用 MSYS2 UCRT64、GCC 與 raylib。

### 專案結構

專案從單一 C++ 檔案拆成數個模組。各模組在 `.h` 宣告供其他檔案呼叫的函式，實作放在對應的 `.cpp`。

| 檔案 | 職責 |
| --- | --- |
| [`life_game.cpp`](life_game.cpp) | 程式入口、頁面切換與模式選擇 |
| [`menu.cpp`](menu.cpp) 與 [`menu.h`](menu.h) | 單族群、雙族群選單及按鍵 |
| [`game.cpp`](game.cpp) 與 [`game.h`](game.h) | 遊戲迴圈、繪圖及操作 |
| [`life_map.cpp`](life_map.cpp) 與 [`life_map.h`](life_map.h) | 預設地圖載入與演化規則 |
| [`egg.cpp`](egg.cpp) 與 [`egg.h`](egg.h) | 彩蛋畫面 |
| [`config.h`](config.h) | 棋盤尺寸、格子大小與頁面類型 |

單族群的 TXT 在 [`single_patterns/`](single_patterns/)，以 `O` 表示活細胞。雙族群的 TXT 在 [`double_patterns/`](double_patterns/)，以 `1` 表示紅色、`2` 表示藍色。兩種模板都用 `.` 表示空格。請從專案根目錄執行，讓程式能找到這些相對路徑。

### 安裝依賴

安裝 [MSYS2](https://www.msys2.org/) 後，開啟 **MSYS2 UCRT64** 終端機，更新套件：

```bash
pacman -Syu
```

若更新過程要求關閉終端機，依指示關閉，再重新開啟 UCRT64 繼續更新。完成後安裝編譯器和 [raylib UCRT64 套件](https://packages.msys2.org/packages/mingw-w64-ucrt-x86_64-raylib)：

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-raylib
```

### 編譯程式

在 UCRT64 終端機切換至專案根目錄，執行：

```bash
g++ -std=c++17 -O2 life_game.cpp menu.cpp game.cpp egg.cpp life_map.cpp -o life_game.exe -lraylib -lopengl32 -lgdi32 -lwinmm
./life_game.exe
```

若使用 VS Code，請讓 C++ 擴充功能使用 UCRT64 的 `g++.exe`，並在建置工作或 Code Runner 的編譯指令中加入上述連結參數。MSYS2 安裝於預設位置時，編譯器路徑為 `C:/msys64/ucrt64/bin/g++.exe`。

自行編譯的 EXE 若要帶到其他電腦，也需要附上相依 DLL；直接使用 Release 遊戲包即可取得已整理好的執行檔與 DLL。

## 常見問題

### 找不到 libraylib.dll 或 libgcc_s_seh-1.dll

請重新下載上方的 Release 遊戲包並完整解壓縮，確認五個 DLL 與 `life_game.exe` 位於同一層。儲存庫的「Code → Download ZIP」是原始碼壓縮檔，不是完整遊戲包。

### 按 SPACE 沒有反應

確認遊戲已暫停，並把游標移到空格。若仍無反應，先點進視窗，再把輸入法切換成英數模式（英／ENG）。

### 放了細胞卻看不到

放置後移開游標，查看它原本蓋住的格子。孤立細胞在恢復演化後會因鄰居不足而死亡。

### 長壽模式很快就不再明顯變化

目前地圖為 **60 × 60**，邊界會改變圖案的演化結果。因此 R-pentomino、Acorn 等模式不一定呈現無限平面上的完整演化過程。

## 目前限制

- 地圖固定為 60 × 60，每格 20 像素，視窗大小為 1200 × 1200。
- 地圖不採用左右、上下相接的環繞邊界。
- 最外圈（列或行索引為 0、59）不會繪製或更新，但目前游標仍能到達並放入細胞。請在內部格子操作，避免產生看不見且持續影響鄰居的邊界細胞。
- 新增模板時，`loadMap()` 尚未驗證空模板、每列長度或過大尺寸。請使用大小一致的字串，並將圖案寬、高限制在 58 格以內，保留外圈。

## 使用的函式庫

- [raylib](https://www.raylib.com/)：視窗、鍵盤輸入與圖形繪製。
- Windows Release 附有 raylib、GLFW、GCC 執行所需的 DLL；第三方授權文字位於遊戲包的 `licenses/` 資料夾。
