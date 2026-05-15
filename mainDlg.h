#ifndef _maindlg_h_
#define _maindlg_h_

#include <QDialog>

#include "logger.h"
#include "console.h"
#include "page0.h"


#include <random>

class QPushButton;
class QStackedWidget;

struct genResults
{
  struct globalProps  props;
};

class mainFrm : public QDialog
{
  Q_OBJECT

public:
  mainFrm(QWidget* p = nullptr);
  virtual ~mainFrm();

public slots:
  void onPageChanged(uint32_t);
  void onPrev();
  void onApply();
  void onNext();
  void onSave();
  void onLoad();
  void onPrint();
  void onQuit();


private:
  void setupUI();
  bool isPageDirty(uint32_t);

  QPushButton*      m_pPrev = nullptr;
  QPushButton*      m_pNext = nullptr;
  QPushButton*      m_pApply = nullptr;
  QPushButton*      m_pSave = nullptr;
  QPushButton*      m_pLoad = nullptr;
  QPushButton*      m_pPrint = nullptr;
  QPushButton*      m_pQuit = nullptr;

  QStackedWidget*   m_widgetStack = nullptr;

  struct genResults   m_results;
  std::random_device* m_pRD = nullptr;
  

  int32_t           m_currentPage = 0;

};

#endif
