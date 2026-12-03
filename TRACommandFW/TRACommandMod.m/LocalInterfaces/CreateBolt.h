#ifndef CreateBolt_H
#define CreateBolt_H

#include "CATStateCommand.h"
#include "CATBoolean.h"
#include "CATDialogAgent.h"
#include "BoltDialog.h"

class CreateBolt : public CATStateCommand
{
    DeclareResource(CreateBolt, CATStateCommand)

public:
    CreateBolt();
    virtual ~CreateBolt();
    virtual void BuildGraph();

    CATBoolean RefreshPreview();
    CATBoolean GenerateBolt();
    CATBoolean CloseDialog();
    void InputChanged(CATCommand * publisher,
                      CATNotification * notification,
                      CATCommandClientData usefulData);

private:
    BoltDialog * _dialog;
    CATDialogAgent * _okAgent;
    CATDialogAgent * _cancelAgent;
};

#endif
