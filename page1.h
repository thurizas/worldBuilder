#ifndef _page1_h_
#define _page1_h_

#include "page0.h"

#include <QWidget>  

#include <random>

class QLineEdit;
class QPushButton;
class QTableWidget;

struct primaryProperties
{
  QString      type;
  double_t     mainMass;
  double_t     maxAge;
  double_t     curAge;
  double_t     luminosity;
  double_t     radius;
  double_t     density;
  double_t     temperature;
  double_t     rocheLimit;
  double_t     minHZone;
  double_t     maxHZone;
  double_t     frostLine;
  double_t     OSL;
  double_t     metallicity;

  uint32_t     nbrCompanions;

  typedef std::tuple<QString, double_t, double_t, double_t, double_t, double_t> multiStarEntry;

  std::array<multiStarEntry, 4> m_comps;
};

class page1 : public QWidget
{
  Q_OBJECT

public:
  page1(std::mt19937&, pGlobalProps, QWidget* parent = nullptr);
  virtual ~page1();

  void onApply();
  void onInitData();
  struct primaryProperties* getprimaryProps() { return &m_res; };

  bool isDirty() { return m_bDirty; }

public slots:
  void generate();


private:
  void setupUI();
  void genMainMass();
  void genCompanions();
  double_t genCompanionMass(uint32_t, uint32_t);
  double_t genLuminosity(double_t mass);
  double_t genTemperature(double_t mass);
  double_t genRadius(double_t mass);
  double_t genDensity(double_t mass);
  double_t genRocheLimit(double_t);
  double_t genFrostLine(double_t);
  void genHZ(double_t, double_t*, double_t*);
  double_t genOSL(double_t);
  double_t genMetallicity();
  void genMainDetails();


  QLineEdit*    m_edtStellarType;
  QLineEdit*    m_edtMainMass;
  QLineEdit*    m_edtMaxAge;
  QLineEdit*    m_edtCutAge;
  QLineEdit*    m_edtCntCompanion;
  QLineEdit*    m_edtCurrentAge;
  QLineEdit*    m_edtRadius;
  QLineEdit*    m_edtDensity;
  QLineEdit*    m_edtLuminosity;
  QLineEdit*    m_edtTemperature;
  QLineEdit*    m_edtHillRadius;
  QLineEdit*    m_edtMinHZone;
  QLineEdit*    m_edtMaxHZone;
  QLineEdit*    m_edtFrostLine;
  QLineEdit*    m_edtOSL;
  QLineEdit*    m_edtMetallicity;
  QTableWidget* m_tblSuns;
  QPushButton*  m_btnGenerate;

  std::mt19937 m_gen;
  pGlobalProps             m_pProps;
  struct primaryProperties m_res;
  bool m_bDirty;
};

#endif

