#include "mainDlg.h"
#include "page0.h"
#include "page1.h"
#include "page2.h"

#include <QApplication>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStackedWidget>
#include <QMessageBox>

#include <random>

mainFrm::mainFrm(QWidget* p) : QDialog(p)
{
  setupUI();

  m_pRD = new std::random_device;
  std::mt19937 gen((*m_pRD)());

  page0* pg00 = new page0;
  page1* pg01 = new page1(gen, &m_results.props);
  page2* pg02 = new page2(gen, &m_results.props, m_widgetStack);
  m_widgetStack->addWidget(pg00);
  m_widgetStack->addWidget(pg01);
  m_widgetStack->addWidget(pg02);
}

mainFrm::~mainFrm()
{

}

void mainFrm::setupUI()
{
  QHBoxLayout* btnBox = new QHBoxLayout;

  QVBoxLayout* mainLayout = new QVBoxLayout(this);

  m_pPrev = new QPushButton;
  m_pPrev->setObjectName("prevBtn");
  m_pPrev->setText("Prev");
  
  m_pApply = new QPushButton;
  m_pApply->setObjectName("applyBtn");
  m_pApply->setText("Apply");

  m_pNext = new QPushButton;
  m_pNext->setObjectName("nextBtn");
  m_pNext->setText("Next");

  m_pSave = new QPushButton;
  m_pSave->setObjectName("saveBtn");
  m_pSave->setText("Save");

  m_pLoad = new QPushButton;
  m_pLoad->setObjectName("loadBtn");
  m_pLoad->setText("Load");

  m_pQuit = new QPushButton;
  m_pQuit->setObjectName("quitBtn");
  m_pQuit->setText("Quit");

  m_pPrint = new QPushButton;
  m_pPrint->setObjectName("printBtn");
  m_pPrint->setText("Print");

  btnBox->addWidget(m_pQuit);
  btnBox->addSpacerItem(new QSpacerItem(40, 16));
  btnBox->addWidget(m_pLoad);
  btnBox->addWidget(m_pSave);
  btnBox->addWidget(m_pPrint);
  btnBox->addSpacerItem(new QSpacerItem(40, 16));
  btnBox->addWidget(m_pPrev);
  btnBox->addWidget(m_pApply);
  btnBox->addWidget(m_pNext);

  m_widgetStack = new QStackedWidget;
  m_widgetStack->setObjectName("widgetStack");
  m_widgetStack->resize(800, 600);

  mainLayout->addWidget(m_widgetStack);
  mainLayout->addLayout(btnBox);

  connect(m_widgetStack, &QStackedWidget::currentChanged, this, &mainFrm::onPageChanged);
  connect(m_pPrev, &QPushButton::clicked, this, &mainFrm::onPrev);
  connect(m_pApply, &QPushButton::clicked, this, &mainFrm::onApply);
  connect(m_pNext, &QPushButton::clicked, this, &mainFrm::onNext);
  connect(m_pSave, &QPushButton::clicked, this, &mainFrm::onSave);
  connect(m_pLoad, &QPushButton::clicked, this, &mainFrm::onLoad);
  connect(m_pPrint, &QPushButton::clicked, this, &mainFrm::onPrint);
  connect(m_pQuit, &QPushButton::clicked, this, &mainFrm::onQuit);
}

void mainFrm::onPageChanged(uint32_t newNdx)
{
  if (newNdx == 0)
  {
    dynamic_cast<page0*>(m_widgetStack->widget(newNdx))->onInitData();
  }
  else if (newNdx == 1)
  {
    dynamic_cast<page1*>(m_widgetStack->widget(newNdx))->onInitData();
  }
}

void mainFrm::onPrev() 
{ 
  uint32_t curPage = m_widgetStack->currentIndex();
  if (curPage == 0)
  {
    CLogger::getInstance()->outMsg(cmdLine, CLogger::level::ERR, "navigation, index out of bounds\n");
  }
  else
  {
    m_widgetStack->setCurrentIndex(curPage - 1);
  }
}
void mainFrm::onApply() 
{ 
  uint32_t curPage = m_widgetStack->currentIndex();

  if (curPage == 0)
  {
    dynamic_cast<page0*>(m_widgetStack->currentWidget())->onApply();
    memcpy(&(m_results.props), (dynamic_cast<page0*>(m_widgetStack->currentWidget())->getProps()), sizeof(m_results.props));
  }
  else if (curPage == 1)
    dynamic_cast<page1*>(m_widgetStack->currentWidget())->onApply();

}

void mainFrm::onNext() 
{ 
  uint32_t cntPages = m_widgetStack->count()-1;               // page index is zero-based
  uint32_t curPage = m_widgetStack->currentIndex();
  if (curPage == cntPages)
  {
    CLogger::getInstance()->outMsg(cmdLine, CLogger::level::ERR, "navigation, index out of bounds\n");
  }
  else
  {
    if (isPageDirty(curPage))
    {
      if (QMessageBox::Yes == QMessageBox::question(this, "Save Changes", "This page has changed, save the values?"))
      {
        onApply();
      }
    }

    m_widgetStack->setCurrentIndex(curPage + 1);
  }
  fprintf(stderr, "In function %s\n", __FUNCTION__); 
}

void mainFrm::onSave() { fprintf(stderr, "In function %s\n", __FUNCTION__); }
void mainFrm::onLoad() { fprintf(stderr, "In function %s\n", __FUNCTION__); }
void mainFrm::onPrint() { fprintf(stderr, "In function %s\n", __FUNCTION__); }


void mainFrm::onQuit()
{
  fprintf(stderr, "In function %s\n", __FUNCTION__);
  QApplication::exit(0);
}


bool mainFrm::isPageDirty(uint32_t ndx)
{
  bool dirty = false;

  if (ndx == 0)
    dirty = dynamic_cast<page0*>(m_widgetStack->widget(ndx))->isDirty();
  else if (ndx == 1)
    dirty = dynamic_cast<page1*>(m_widgetStack->widget(ndx))->isDirty();

  return dirty;
}
