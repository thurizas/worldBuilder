#ifndef _page2_h_
#define _page2_h_

#include "page0.h"
#include "page1.h"

#include <QWidget>

class QPushButton;
class QTableWidget;
class QStackedWidget;

class page2 : public QWidget
{
  Q_OBJECT

public:
  page2(std::mt19937&, pGlobalProps, QStackedWidget*, QWidget* parent = nullptr);
  virtual ~page2();

  void onApply();

public slots:
  void generate();

private:
  void setupUI();
  void genDisk();
  void genOrbits();


  std::mt19937              m_gen;
  pGlobalProps              m_pProps;
  struct primaryProperties* m_pPrim;

  QStackedWidget*           m_stack;
  QPushButton*              m_btnGenerate;
  QTableWidget*             m_tblOrbits;

  double_t                  m_diskMassFactor;
  double_t                  m_diskMassModifier;
  double_t                  m_planetesimalMass;
  double_t                  m_diskInnerEdge;
  double_t                  m_formationIceLine;
  double_t                  m_slowAccretionLine;
  double_t                  m_forbiddenZone;

  QLineEdit*                m_edtPlanetesimalMass;
  QLineEdit*                m_edtDiskInnerEdge;
  QLineEdit*                m_edtFormationIceLine;
  QLineEdit*                m_edtSlowAccretionLine;
  QLineEdit*                m_edtForbiddenZone;
};

#endif

