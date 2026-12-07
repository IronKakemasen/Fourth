#include "Engine/EngineInterface.h"
#include "Application/AllSceneIncludes.h"


int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    //新たなシーンを作成するときは、パワーシェルでジェーソンファイル作成＆レジストリー登録も忘れずに
#ifdef _DEBUG

    aFourth<RenderingTestScene,TestScene> engineInterface({ "RenderingTestScene" ,"Test"});

#else

    aFourth<RenderingTestScene> engineInterface({ "RenderingTestScene" });

#endif // _DEBUG


    engineInterface.Run();

    return 0;
}
