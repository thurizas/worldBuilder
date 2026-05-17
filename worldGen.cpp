#include <QApplication>
#include "mainDlg.h"

#ifdef __WIN32
#include <windows.h>
#include "XGetopt.h"
#else
#include <unistd.h>
#endif

static uint32_t g_dbgLevel = CLogger::level::DEBUG; //CLogger::level::WARNING;

int main(int argc, char** argv)
{

  allocConsole();

  QApplication  theApp(argc, argv);


  CLogger* pLogger = CLogger::getInstance();
  pLogger->regOutDevice(0, cmdColorOut);
  pLogger->setLevel(g_dbgLevel);
  pLogger->outMsg(cmdLine, CLogger::level::SUCCESS, "logging engine initialized, log level is %d", g_dbgLevel);

  mainFrm    mainfrm;

  uint32_t  ret = mainfrm.exec();

  pLogger->delInstance();
  deallocConsole();

  return ret;
}