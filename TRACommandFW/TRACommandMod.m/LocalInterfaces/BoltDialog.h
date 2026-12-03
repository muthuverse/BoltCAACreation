#ifndef BoltDialog_H
#define BoltDialog_H

#include "CATDlgDialog.h"
#include "CATDlgInclude.h"
#include "CATUnicodeString.h"

struct BoltSpecification;

class BoltDialog : public CATDlgDialog
{
    DeclareResource(BoltDialog, CATDlgDialog)

public:
    BoltDialog();
    virtual ~BoltDialog();

    void Build();
    CATDlgCombo * GetSizeCombo();
    CATDlgEditor * GetLengthEditor();
    CATDlgEditor * GetPitchEditor();
    CATDlgEditor * GetThreadLengthEditor();
    CATDlgEditor * GetShankDiameterEditor();
    CATDlgEditor * GetHeadHeightEditor();
    CATDlgEditor * GetAcrossFlatsEditor();
    CATDlgEditor * GetStatusEditor();

    void SetPitch(double value);
    void SetThreadLength(double value);
    void SetDimensionValues(const BoltSpecification & bolt);
    void SetStatus(const CATUnicodeString & value);

private:
    CATDlgLabel * _sizeLabel;
    CATDlgCombo * _sizeCombo;
    CATDlgLabel * _lengthLabel;
    CATDlgEditor * _lengthEditor;
    CATDlgLabel * _pitchLabel;
    CATDlgEditor * _pitchEditor;
    CATDlgLabel * _threadLengthLabel;
    CATDlgEditor * _threadLengthEditor;
    CATDlgLabel * _shankLimitLabel;
    CATDlgEditor * _shankDiameterEditor;
    CATDlgLabel * _headHeightLimitLabel;
    CATDlgEditor * _headHeightEditor;
    CATDlgLabel * _acrossFlatsLimitLabel;
    CATDlgEditor * _acrossFlatsEditor;
    CATDlgLabel * _statusLabel;
    CATDlgEditor * _statusEditor;
};

#endif
