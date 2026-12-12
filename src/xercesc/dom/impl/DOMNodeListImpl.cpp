/*
 * Licensed to the Apache Software Foundation (ASF) under one or more
 * contributor license agreements.  See the NOTICE file distributed with
 * this work for additional information regarding copyright ownership.
 * The ASF licenses this file to You under the Apache License, Version 2.0
 * (the "License"); you may not use this file except in compliance with
 * the License.  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/*
 * $Id$
 */


#include <xercesc/util/XercesDefs.hpp>
#include "DOMNodeListImpl.hpp"
#include "DOMCasts.hpp"
#include "DOMDocumentImpl.hpp"

XERCES_CPP_NAMESPACE_BEGIN


DOMNodeListImpl::DOMNodeListImpl(DOMParentNode *node)
:   fNode(node)
{
}


DOMNodeListImpl:: ~DOMNodeListImpl()
{
}


// Only lists longer than this get a cache entry; shorter lists cost no memory
// and are walked from the first child, as before.
static const XMLSize_t gDirectWalkLimit = 16;


// Forward steps use getNextSibling(): castToChildImpl() does a dynamic_cast,
// which costs many times more than the step itself.

XMLSize_t DOMNodeListImpl::getLength() const{
    if (!fNode)
        return 0;

    // Short lists are counted, without looking at the cache
    XMLSize_t count = 0;
    DOMNode *node = fNode->fFirstChild;
    for (; node != 0 && count <= gDirectWalkLimit; node = node->getNextSibling())
        ++count;
    if (count <= gDirectWalkLimit)
        return count;

    DOMDocumentImpl* doc = (DOMDocumentImpl*)fNode->fOwnerDocument;
    if (doc) {
        XMLSize_t length = doc->getChildListPosition(fNode->fContainingNode).fLength;
        if (length != 0)
            return length;
    }
    for (; node != 0; node = node->getNextSibling())
        ++count;
    if (doc)
        doc->setChildListLength(fNode->fContainingNode, count);
    return count;
}


static XMLSize_t distance(XMLSize_t a, XMLSize_t b)
{
    return a > b ? a - b : b - a;
}

DOMNode *DOMNodeListImpl::item(XMLSize_t index) const{
    if (!fNode)
        return 0;

    // The document holds the cache (see DOMDocumentImpl.hpp); a document type
    // created outside any document has none
    DOMDocumentImpl* doc = index < gDirectWalkLimit ? 0 : (DOMDocumentImpl*)fNode->fOwnerDocument;

    XMLSize_t i = 0;
    DOMNode *node = fNode->fFirstChild;
    if (doc) {
        DOMDocumentImpl::ChildListPosition pos = doc->getChildListPosition(fNode->fContainingNode);
        if (pos.fNode && distance(index, pos.fIndex) < index) {
            i = pos.fIndex;
            node = pos.fNode;
        }
    }
    for (; i < index && node != 0; ++i)
        node = node->getNextSibling();
    for (; i > index; --i)
        node = castToChildImpl(node)->previousSibling;

    // Remember where long lists were read (a node at this index makes it long)
    if (doc && node != 0)
        doc->setChildListNode(fNode->fContainingNode, i, node);
    return node;
}


XERCES_CPP_NAMESPACE_END
