import os
from SCons.Script import DefaultEnvironment

env = DefaultEnvironment()

# 取得專案目錄
PROJECT_DIR = env['PROJECT_DIR']

# DSP Library 路徑
DSP_LIB_DIR = os.path.join(PROJECT_DIR, "lib")
DSP_LIB_NAME = "lib_DSP_V1.02.a"
DSP_LIB_PATH = os.path.join(DSP_LIB_DIR, DSP_LIB_NAME)

# 連結實際 DSP Library (硬體模式)
# 確認檔案存在
if os.path.exists(DSP_LIB_PATH):
    # 使用 LIBS 和 LIBPATH 加入 library
    env.Append(
        LIBPATH=[DSP_LIB_DIR],
        LIBS=[env.File(DSP_LIB_PATH)]
    )
    print(f"Added DSP Library: {DSP_LIB_PATH}")
else:
    print(f"WARNING: DSP Library not found: {DSP_LIB_PATH}")
