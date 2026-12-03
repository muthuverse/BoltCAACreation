#include "BoltDialog.h"
#include "CATApplicationFrame.h"
#include "CATDlgGridConstraints.h"
#include "CATUnicodeString.h"
#include "BoltSpecification.h"
#include <stdio.h>

namespace
{
    void SetLimitEditorValue(CATDlgEditor * editor, double minimum)
    {
        if (editor == NULL)
            return;

        CATUnicodeString text;
        text.BuildFromNum(minimum, "%g");
        editor->SetText(text);
    }

    CATUnicodeString BuildDimensionRanges(const BoltSpecification & bolt)
    {
        char buffer[192];
        sprintf(buffer, "mm ds %g-%g | k %g-%g | s %g-%g",
                bolt.shankDiameterMin, bolt.shankDiameterMax,
                bolt.headHeightMin, bolt.headHeightMax,
                bolt.acrossFlatsMin, bolt.acrossFlatsMax);
        return CATUnicodeString(buffer);
    }
}

BoltDialog::BoltDialog() :
    CATDlgDialog((CATApplicationFrame::GetApplicationFrame())->GetMainWindow(),
                 "BoltDialog", CATDlgWndBtnOKCancel | CATDlgGridLayout),
    _sizeLabel(NULL), _sizeCombo(NULL), _lengthLabel(NULL), _lengthEditor(NULL),
    _pitchLabel(NULL), _pitchEditor(NULL), _threadLengthLabel(NULL), _threadLengthEditor(NULL),
    _shankLimitLabel(NULL), _shankDiameterEditor(NULL), _headHeightLimitLabel(NULL),
    _headHeightEditor(NULL), _acrossFlatsLimitLabel(NULL), _acrossFlatsEditor(NULL),
    _statusLabel(NULL), _statusEditor(NULL)
{
}

BoltDialog::~BoltDialog()
{
    _sizeLabel = NULL;
    _sizeCombo = NULL;
    _lengthLabel = NULL;
    _lengthEditor = NULL;
    _pitchLabel = NULL;
    _pitchEditor = NULL;
    _threadLengthLabel = NULL;
    _threadLengthEditor = NULL;
    _shankLimitLabel = NULL;
    _shankDiameterEditor = NULL;
    _headHeightLimitLabel = NULL;
    _headHeightEditor = NULL;
    _acrossFlatsLimitLabel = NULL;
    _acrossFlatsEditor = NULL;
    _statusLabel = NULL;
    _statusEditor = NULL;
}

void BoltDialog::Build()
{
    int i;
    int count = 0;
    const BoltSpecification * specifications = GetBoltSpecifications(count);

    _sizeLabel = new CATDlgLabel(this, "SizeLabel");
    _sizeLabel->SetTitle("Size d:");
    _sizeLabel->SetGridConstraints(0, 0, 1, 1, CATGRID_4SIDES);
    _sizeCombo = new CATDlgCombo(this, "SizeCombo", CATDlgCmbDropDown);
    _sizeCombo->SetGridConstraints(0, 1, 1, 1, CATGRID_4SIDES);
    for (i = 0; i < count; ++i)
        _sizeCombo->SetLine(specifications[i].size);
    _sizeCombo->SetSelect(0, 0);
    // Show several table entries when the dropdown opens. A height of one
    // made it appear as though M5 were the only available bolt size.
    _sizeCombo->SetVisibleTextHeight(8);

    _lengthLabel = new CATDlgLabel(this, "LengthLabel");
    _lengthLabel->SetTitle("Length L (mm):");
    _lengthLabel->SetGridConstraints(1, 0, 1, 1, CATGRID_4SIDES);
    _lengthEditor = new CATDlgEditor(this, "LengthEditor", CATDlgEdtNumerical);
    _lengthEditor->SetGridConstraints(1, 1, 1, 1, CATGRID_4SIDES);
    _lengthEditor->SetText("100");
    _lengthEditor->SetVisibleTextWidth(12);

    _pitchLabel = new CATDlgLabel(this, "PitchLabel");
    _pitchLabel->SetTitle("Pitch P (mm):");
    _pitchLabel->SetGridConstraints(2, 0, 1, 1, CATGRID_4SIDES);
    _pitchEditor = new CATDlgEditor(this, "PitchEditor", CATDlgEdtReadOnly);
    _pitchEditor->SetGridConstraints(2, 1, 1, 1, CATGRID_4SIDES);
    _pitchEditor->SetVisibleTextWidth(12);

    _threadLengthLabel = new CATDlgLabel(this, "ThreadLengthLabel");
    _threadLengthLabel->SetTitle("Thread length b (mm):");
    _threadLengthLabel->SetGridConstraints(3, 0, 1, 1, CATGRID_4SIDES);
    _threadLengthEditor = new CATDlgEditor(this, "ThreadLengthEditor", CATDlgEdtReadOnly);
    _threadLengthEditor->SetGridConstraints(3, 1, 1, 1, CATGRID_4SIDES);
    _threadLengthEditor->SetVisibleTextWidth(12);

    _shankLimitLabel = new CATDlgLabel(this, "ShankLimitLabel");
    _shankLimitLabel->SetTitle("Shank diameter ds (mm):");
    _shankLimitLabel->SetGridConstraints(4, 0, 1, 1, CATGRID_4SIDES);
    _shankDiameterEditor = new CATDlgEditor(this, "ShankDiameterEditor", CATDlgEdtFloat);
    _shankDiameterEditor->SetGridConstraints(4, 1, 1, 1, CATGRID_4SIDES);
    _shankDiameterEditor->SetVisibleTextWidth(12);

    _headHeightLimitLabel = new CATDlgLabel(this, "HeadHeightLimitLabel");
    _headHeightLimitLabel->SetTitle("Head height k (mm):");
    _headHeightLimitLabel->SetGridConstraints(5, 0, 1, 1, CATGRID_4SIDES);
    _headHeightEditor = new CATDlgEditor(this, "HeadHeightEditor", CATDlgEdtFloat);
    _headHeightEditor->SetGridConstraints(5, 1, 1, 1, CATGRID_4SIDES);
    _headHeightEditor->SetVisibleTextWidth(12);

    _acrossFlatsLimitLabel = new CATDlgLabel(this, "AcrossFlatsLimitLabel");
    _acrossFlatsLimitLabel->SetTitle("Across flats s (mm):");
    _acrossFlatsLimitLabel->SetGridConstraints(6, 0, 1, 1, CATGRID_4SIDES);
    _acrossFlatsEditor = new CATDlgEditor(this, "AcrossFlatsEditor", CATDlgEdtFloat);
    _acrossFlatsEditor->SetGridConstraints(6, 1, 1, 1, CATGRID_4SIDES);
    _acrossFlatsEditor->SetVisibleTextWidth(12);

    _statusLabel = new CATDlgLabel(this, "StatusLabel");
    _statusLabel->SetTitle("Status:");
    _statusLabel->SetGridConstraints(7, 0, 1, 1, CATGRID_4SIDES);
    _statusEditor = new CATDlgEditor(this, "StatusEditor", CATDlgEdtReadOnly);
    _statusEditor->SetGridConstraints(7, 1, 1, 1, CATGRID_4SIDES);
    _statusEditor->SetVisibleTextWidth(64);

    SetOKTitle("Create");
    SetCANCELTitle("Cancel");
    if (count > 0)
        SetDimensionValues(specifications[0]);
}

CATDlgCombo * BoltDialog::GetSizeCombo() { return _sizeCombo; }
CATDlgEditor * BoltDialog::GetLengthEditor() { return _lengthEditor; }
CATDlgEditor * BoltDialog::GetPitchEditor() { return _pitchEditor; }
CATDlgEditor * BoltDialog::GetThreadLengthEditor() { return _threadLengthEditor; }
CATDlgEditor * BoltDialog::GetShankDiameterEditor() { return _shankDiameterEditor; }
CATDlgEditor * BoltDialog::GetHeadHeightEditor() { return _headHeightEditor; }
CATDlgEditor * BoltDialog::GetAcrossFlatsEditor() { return _acrossFlatsEditor; }
CATDlgEditor * BoltDialog::GetStatusEditor() { return _statusEditor; }

void BoltDialog::SetPitch(double value)
{
    CATUnicodeString text;
    text.BuildFromNum(value, "%g");
    _pitchEditor->SetText(text);
}

void BoltDialog::SetThreadLength(double value)
{
    CATUnicodeString text;
    text.BuildFromNum(value, "%g");
    _threadLengthEditor->SetText(text);
}

void BoltDialog::SetDimensionValues(const BoltSpecification & bolt)
{
    SetLimitEditorValue(_shankDiameterEditor, bolt.shankDiameterMin);
    SetLimitEditorValue(_headHeightEditor, bolt.headHeightMin);
    SetLimitEditorValue(_acrossFlatsEditor, bolt.acrossFlatsMin);
    SetStatus(BuildDimensionRanges(bolt));
}

void BoltDialog::SetStatus(const CATUnicodeString & value)
{
    _statusEditor->SetText(value);
}
