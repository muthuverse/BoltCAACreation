#include "CreateBolt.h"
#include "BoltSpecification.h"

#include "CATCreateExternalObject.h"
#include "CATDocumentServices.h"
#include "CATDocument.h"
#include "CATSession.h"
#include "CATIIniInteractiveSession.h"
#include "CATIEditor.h"
#include "CATFrmEditor.h"
#include "CATInit.h"
#include "CATIPrtContainer.h"
#include "CATIPrtPart.h"
#include "CATISpecObject.h"
#include "CATISketchFactory.h"
#include "CATISketch.h"
#include "CATI2DWFFactory.h"
#include "CATIPrtFactory.h"
#include "CATIPad.h"
#include "CATUnicodeString.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

CATCreateClass(CreateBolt);

namespace
{
    const double BoltPi = 3.14159265358979323846;

    void SetDialogStatus(BoltDialog * dialog, const char * message)
    {
        if (dialog != NULL)
            dialog->SetStatus(CATUnicodeString(message));
    }

    void SetRangeWarning(BoltDialog * dialog,
                         const char * dimension,
                         double minimum,
                         double maximum)
    {
        char message[128];
        sprintf(message, "Warning: %s must be %g-%g mm.", dimension, minimum, maximum);
        SetDialogStatus(dialog, message);
    }

    int GetSelectedSizeIndex(BoltDialog * dialog, int count)
    {
        if (dialog == NULL || dialog->GetSizeCombo() == NULL)
            return -1;

        int index = dialog->GetSizeCombo()->GetSelect();
        if (index < 0 || index >= count)
            return -1;
        return index;
    }

    int ParseLength(BoltDialog * dialog, double & length)
    {
        CATUnicodeString text = dialog->GetLengthEditor()->GetText();
        if (text.GetLengthInChar() == 0 || !text.ConvertToNum(&length))
            return 0;
        if (!(length > 0.0) || length > DBL_MAX)
            return 0;
        return 1;
    }

    int ParsePositiveEditor(CATDlgEditor * editor, double & value)
    {
        if (editor == NULL)
            return 0;
        CATUnicodeString text = editor->GetText();
        if (text.GetLengthInChar() == 0 || !text.ConvertToNum(&value))
            return 0;
        return value > 0.0 && value < DBL_MAX;
    }

    int CreatePadFromSketch(CATIPrtContainer_var & container,
                            CATISpecObject_var & part,
                            CATISpecObject_var & sketchSpec,
                            double length)
    {
        CATIPrtFactory_var partFactory = container;
        CATISpecObject_var padSpec = partFactory->CreatePad(sketchSpec);
        if (padSpec == NULL_var)
            return 0;

        CATIPad_var pad = padSpec;
        pad->ModifyEndOffset(length);
        part->Update();
        return 1;
    }

    CATISpecObject_var CreateSketchAt(CATISketchFactory_var & sketchFactory, double z)
    {
        double origin[3] = {0.0, 0.0, z};
        double horizontal[3] = {1.0, 0.0, 0.0};
        double vertical[3] = {0.0, 1.0, 0.0};
        return sketchFactory->CreateSketch(origin, horizontal, vertical);
    }

    int AddHexHead(CATIPrtContainer_var & container,
                   CATISpecObject_var & part,
                   CATISketchFactory_var & sketchFactory,
                   double acrossFlats,
                   double headHeight)
    {
        CATISpecObject_var sketchSpec = CreateSketchAt(sketchFactory, 0.0);
        if (sketchSpec == NULL_var)
            return 0;

        CATISketch_var sketch = sketchSpec;
        sketch->OpenEdition();
        CATI2DWFFactory_var geometryFactory = sketch;
        const double radius = acrossFlats / 1.7320508075688772935;
        int i;
        for (i = 0; i < 6; ++i)
        {
            int next = (i + 1) % 6;
            double angle1 = BoltPi / 6.0 + BoltPi / 3.0 * i;
            double angle2 = BoltPi / 6.0 + BoltPi / 3.0 * next;
            double start[2] = {radius * cos(angle1), radius * sin(angle1)};
            double end[2] = {radius * cos(angle2), radius * sin(angle2)};
            geometryFactory->CreateLine(start, end);
        }
        sketch->CloseEdition();
        return CreatePadFromSketch(container, part, sketchSpec, headHeight);
    }

    int AddCylinder(CATIPrtContainer_var & container,
                    CATISpecObject_var & part,
                    CATISketchFactory_var & sketchFactory,
                    double startZ,
                    double diameter,
                    double length)
    {
        CATISpecObject_var sketchSpec = CreateSketchAt(sketchFactory, startZ);
        if (sketchSpec == NULL_var)
            return 0;

        CATISketch_var sketch = sketchSpec;
        sketch->OpenEdition();
        CATI2DWFFactory_var geometryFactory = sketch;
        double center[2] = {0.0, 0.0};
        geometryFactory->CreateCircle(center, diameter / 2.0);
        sketch->CloseEdition();
        return CreatePadFromSketch(container, part, sketchSpec, length);
    }

    int BuildBoltPart(CATDocument * document,
                      const BoltSpecification & bolt,
                      double length,
                      double threadLength,
                      double shankDiameter,
                      double headHeight,
                      double acrossFlats)
    {
        CATInit * init = NULL;
        if (document == NULL || document->QueryInterface(IID_CATInit, (void **)&init) != S_OK || init == NULL)
            return 0;

        CATBaseUnknown * root = init->GetRootContainer("CATIPrtContainer");
        if (root == NULL)
            return 0;
        CATIPrtContainer * rawContainer = (CATIPrtContainer *)root;
        CATIPrtContainer_var container = rawContainer;
        CATISpecObject_var part = container->GetPart();
        if (part == NULL_var)
            return 0;

        CATISketchFactory_var sketchFactory = container;
        if (!AddHexHead(container, part, sketchFactory, acrossFlats, headHeight))
            return 0;

        const double shankLength = length - threadLength;
        if (!AddCylinder(container, part, sketchFactory, headHeight, shankDiameter, shankLength))
            return 0;

        if (!AddCylinder(container, part, sketchFactory, headHeight + shankLength,
                         bolt.size[0] ? atof(bolt.size + 1) : 0.0, threadLength))
            return 0;

        part->Update();
        return 1;
    }
}

CreateBolt::CreateBolt() :
    CATStateCommand("CreateBolt", CATDlgEngOneShot, CATCommandModeExclusive),
    _dialog(NULL), _okAgent(NULL), _cancelAgent(NULL)
{
}

CreateBolt::~CreateBolt()
{
    if (_dialog != NULL)
        _dialog->RequestDelayedDestruction();
    if (_okAgent != NULL)
        _okAgent->RequestDelayedDestruction();
    if (_cancelAgent != NULL)
        _cancelAgent->RequestDelayedDestruction();
}

void CreateBolt::BuildGraph()
{
    _dialog = new BoltDialog();
    _dialog->Build();
    _dialog->SetVisibility(CATDlgShow);

    CATDialogState * state = GetInitialState("BoltInputState");
    _okAgent = new CATDialogAgent("BoltOKAgent");
    _cancelAgent = new CATDialogAgent("BoltCancelAgent");

    _okAgent->AcceptOnNotify(_dialog, _dialog->GetDiaOKNotification());
    _cancelAgent->AcceptOnNotify(_dialog, _dialog->GetDiaCANCELNotification());
    _cancelAgent->AcceptOnNotify(_dialog, _dialog->GetWindCloseNotification());

    AddAnalyseNotificationCB(_dialog->GetSizeCombo(),
                             _dialog->GetSizeCombo()->GetComboSelectNotification(),
                             (CATCommandMethod)&CreateBolt::InputChanged, NULL);
    AddAnalyseNotificationCB(_dialog->GetLengthEditor(),
                             _dialog->GetLengthEditor()->GetEditModifyNotification(),
                             (CATCommandMethod)&CreateBolt::InputChanged, NULL);

    state->AddDialogAgent(_okAgent);
    state->AddDialogAgent(_cancelAgent);

    AddTransition(state, state, IsOutputSetCondition(_okAgent),
                  Action((ActionMethod)&CreateBolt::GenerateBolt));
    AddTransition(state, NULL, IsOutputSetCondition(_cancelAgent),
                  Action((ActionMethod)&CreateBolt::CloseDialog));

    RefreshPreview();
}

void CreateBolt::InputChanged(CATCommand * publisher,
                              CATNotification * notification,
                              CATCommandClientData usefulData)
{
    if (_dialog != NULL)
    {
        if (publisher == _dialog->GetSizeCombo())
        {
            int count = 0;
            const BoltSpecification * specifications = GetBoltSpecifications(count);
            int index = GetSelectedSizeIndex(_dialog, count);
            if (index >= 0)
                _dialog->SetDimensionValues(specifications[index]);
        }
        RefreshPreview();
    }
}

CATBoolean CreateBolt::RefreshPreview()
{
    if (_dialog == NULL)
        return TRUE;

    int count = 0;
    const BoltSpecification * specifications = GetBoltSpecifications(count);
    int index = GetSelectedSizeIndex(_dialog, count);
    double length = 0.0;

    if (index < 0)
    {
        _dialog->SetPitch(0.0);
        _dialog->GetThreadLengthEditor()->SetText("");
        return TRUE;
    }

    _dialog->SetPitch(specifications[index].pitch);
    if (!ParseLength(_dialog, length))
    {
        _dialog->GetThreadLengthEditor()->SetText("");
        return TRUE;
    }

    int band = GetBoltLengthBand(length);
    int resolvedBand = ResolveBoltThreadLength(specifications[index], band);
    if (resolvedBand < 0)
    {
        _dialog->GetThreadLengthEditor()->SetText("");
        return TRUE;
    }

    _dialog->SetThreadLength(specifications[index].threadLength[resolvedBand]);
    return TRUE;
}

CATBoolean CreateBolt::GenerateBolt()
{
    int count = 0;
    const BoltSpecification * specifications = GetBoltSpecifications(count);
    int index = GetSelectedSizeIndex(_dialog, count);
    double length = 0.0;

    if (index < 0)
    {
        SetDialogStatus(_dialog, "Select a bolt size.");
        return TRUE;
    }
    if (!ParseLength(_dialog, length))
    {
        SetDialogStatus(_dialog, "Enter a positive finite length in mm.");
        return TRUE;
    }

    const BoltSpecification & bolt = specifications[index];
    double shankDiameter = 0.0;
    double headHeight = 0.0;
    double acrossFlats = 0.0;
    if (!ParsePositiveEditor(_dialog->GetShankDiameterEditor(), shankDiameter) ||
        !ParsePositiveEditor(_dialog->GetHeadHeightEditor(), headHeight) ||
        !ParsePositiveEditor(_dialog->GetAcrossFlatsEditor(), acrossFlats))
    {
        SetDialogStatus(_dialog, "Enter positive numeric values for ds, k, and s.");
        return TRUE;
    }
    if (shankDiameter < bolt.shankDiameterMin || shankDiameter > bolt.shankDiameterMax)
    {
        SetRangeWarning(_dialog, "ds", bolt.shankDiameterMin, bolt.shankDiameterMax);
        return TRUE;
    }
    if (headHeight < bolt.headHeightMin || headHeight > bolt.headHeightMax)
    {
        SetRangeWarning(_dialog, "k", bolt.headHeightMin, bolt.headHeightMax);
        return TRUE;
    }
    if (acrossFlats < bolt.acrossFlatsMin || acrossFlats > bolt.acrossFlatsMax)
    {
        SetRangeWarning(_dialog, "s", bolt.acrossFlatsMin, bolt.acrossFlatsMax);
        return TRUE;
    }

    int resolvedBand = ResolveBoltThreadLength(bolt, GetBoltLengthBand(length));
    if (resolvedBand < 0)
    {
        SetDialogStatus(_dialog, "No thread length is available for this size.");
        return TRUE;
    }
    double threadLength = bolt.threadLength[resolvedBand];
    if (threadLength >= length)
    {
        SetDialogStatus(_dialog, "Resolved b must be shorter than L.");
        return TRUE;
    }

    CATSession * session = CATSession::GetPtrSession();
    CATIIniInteractiveSession * interactiveSession = NULL;
    if (session == NULL ||
        session->QueryInterface(IID_CATIIniInteractiveSession,
                                 (void **)&interactiveSession) != S_OK ||
        interactiveSession == NULL)
    {
        SetDialogStatus(_dialog, "CATIA interactive document service is unavailable.");
        return TRUE;
    }

    CATIEditor * newEditor = NULL;
    CATUnicodeString partType("Part");
    HRESULT result = interactiveSession->New(partType, &newEditor);
    if (result != S_OK || newEditor == NULL || newEditor->GetEditor() == NULL)
    {
        if (newEditor != NULL)
            interactiveSession->Close(newEditor);
        interactiveSession->Release();
        SetDialogStatus(_dialog, "CATIA could not open a new CATPart window.");
        return TRUE;
    }

    CATDocument * newDocument = newEditor->GetEditor()->GetDocument();
    if (newDocument == NULL)
    {
        interactiveSession->Close(newEditor);
        interactiveSession->Release();
        SetDialogStatus(_dialog, "CATIA opened a Part window without a document.");
        return TRUE;
    }

    if (!BuildBoltPart(newDocument, bolt, length, threadLength,
                       shankDiameter, headHeight, acrossFlats))
    {
        interactiveSession->Close(newEditor);
        interactiveSession->Release();
        SetDialogStatus(_dialog, "CATIA could not build the bolt features.");
        return TRUE;
    }

    interactiveSession->Release();

    CATUnicodeString title("Bolt CATPart created.");
    _dialog->SetStatus(title);
    _dialog->SetVisibility(CATDlgHide);
    _dialog->RequestDelayedDestruction();
    _dialog = NULL;
    RequestDelayedDestruction();
    return TRUE;
}

CATBoolean CreateBolt::CloseDialog()
{
    if (_dialog != NULL)
    {
        _dialog->SetVisibility(CATDlgHide);
        _dialog->RequestDelayedDestruction();
        _dialog = NULL;
    }
    RequestDelayedDestruction();
    return TRUE;
}
