#ifndef _page0_h_
#define _page0_h_

#include <QWidget>

class QCheckBox;

typedef struct globalProps
{
  bool earthLike = false;
  bool allowManual = false;
} globalPropsT, * pGlobalProps;

class page0 : public QWidget
{
  Q_OBJECT

public:
  page0(QWidget* parent = nullptr);
  virtual ~page0();

  void onApply();
  void onInitData();
  globalPropsT* getProps() { return &m_props; }

  bool isDirty() { return m_bDirty; }

public slots:
  void onChkEarthLikeToggled();
  void onChkManualEntryToggled();

private:
  void setupUI();

  QCheckBox* m_chkAllowManual;
  QCheckBox* m_chkEarthLike;

  globalPropsT    m_props;
  bool m_bDirty;

};

#endif

